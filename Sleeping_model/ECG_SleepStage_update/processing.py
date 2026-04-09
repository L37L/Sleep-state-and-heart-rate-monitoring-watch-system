import wfdb
import numpy as np
from scipy.interpolate import interp1d
from scipy import stats
from scipy.signal import find_peaks
import torch
from torch.utils.data import Dataset, DataLoader
from sklearn.model_selection import train_test_split
import warnings
import mne
from pan_tompkins import *
from sklearn.preprocessing import StandardScaler

# 常量定义
FS = 250  # MIT-BIH标准采样率
TARGET_DURATION = 2 * 3600  # 2小时（秒）
RESAMPLE_FS = 2  # 重采样频率
# SEGMENT = 56        # 总段数
# SEGMENT_LENGTH = 256  # 每个段的长度
SEGMENT = 240        # 总段数
SEGMENT_LENGTH = 60  # 每个段的长度

# --------------------- 构建数据集 ----------------------
class SleepDataset(Dataset):
    def __init__(self, record_names):
        """
        初始化数据集
        :param record_names: 记录名称列表（如 ["record_001", "record_002"]）
        """
        self.record_names = record_names  # 保存记录名称列表
        self.segments = []
        self.labels = []

    def __len__(self):
        # 返回总样本数（所有记录的片段总和）
        return len(self.segments)

    def __getitem__(self, idx):
        # 返回单个样本
        return self.segments[idx], self.labels[idx]

def split_dataset(all_records, data_paths, label_paths, val_size=0.1, random_seed=43):
    """
    划分数据集
    :param all_records: 所有记录名称列表
    :return: (训练集, 验证集, 测试集) 的Dataset对象
    """
    all_segments = []
    all_labels = []
    if all_records:
        for record in all_records:
            seg, lbl = process_record_MIT(record)
            all_segments.extend(seg)  # 假设seg形状为 (240, 60)
            all_labels.extend(lbl)  # 假设lbl形状为 (240,)
    if data_paths:
        for data_path, label_path in zip(data_paths, label_paths):
            data = process_record_HAA(data_path, label_path)
            seg = data['segments']
            lbl = data['label']
            all_segments.extend(seg)  # 假设seg形状为 (240, 60)
            all_labels.extend(lbl)  # 假设lbl形状为 (240,)

    # 直接划分样本
    X_train, X_val, y_train, y_val = train_test_split(
        all_segments, all_labels,
        test_size=val_size,
        random_state=random_seed
    )

    # 创建数据集
    def _create_dataset(X, y):
        dataset = SleepDataset([])
        dataset.segments = torch.FloatTensor(np.array(X).reshape(-1, 1, 60))
        dataset.labels = torch.LongTensor(np.array(y))
        return dataset

    return _create_dataset(X_train, y_train), _create_dataset(X_val, y_val)


# ===================== 数据读取函数 =====================
def load_sleep_data_MIT(record_path, fs=250):
    """
    加载ECG信号和睡眠阶段标注数据
    Parameters:
        record_path (str): 数据文件路径（不含扩展名）
        annotation_ext (str): 标注文件扩展名
        fs (int): 采样率（Hz）
    Returns:
        dict: 包含处理后的数据字典
    """
    # 读取ECG信号
    signals, fields = wfdb.rdsamp(record_path, channels=[0])
    ecg = signals[:, 0]

    # 计算瞬时心率
    peaks, _ = find_peaks(ecg, height=np.mean(ecg) * 2, distance=fs // 2)
    rr_intervals = np.diff(peaks) / fs              # R-R间期
    instantaneous_hr = 60 / rr_intervals
    normalized_hr = (instantaneous_hr - np.mean(instantaneous_hr)) / np.std(instantaneous_hr)   # Z-score标准化
    time_hr = peaks[1:] / fs / 3600  # 转换为小时

    # 读取并处理睡眠阶段标注
    annotations = wfdb.rdann(record_path, 'st')
    annotation_samples = annotations.sample
    annotation_symbols = [note.split()[0] for note in annotations.aux_note]      # 只读取首字母

    # 映射睡眠阶段到数值
    stage_mapping = {
        'W': 0,  # Wake
        'R': 3,  # REM
        '1': 1,  # Light
        '2': 1,  # Light
        '3': 2,  # Deep
        '4': 2,  # Deep
        '?': 0  # 未知阶段归为Wake
    }
    hypnogram_values = [stage_mapping.get(s, 0) for s in annotation_symbols]
    annotation_times = annotation_samples / fs / 3600  # 转换为小时

    """加载MIT-BIH标注的R峰位置"""
    # 读取QRS标注（假设扩展名为atr）
    annotation_r = wfdb.rdann(record_path, 'ecg')

    # 筛选有效R峰（MIT-BIH标注中0代表正常搏动）
    valid_symbols = 'N'
    r_peaks = [anno[0] for anno in zip(annotation_r.sample, annotation_r.symbol)
               if anno[1] in valid_symbols]

    return {
        'ecg': ecg,                             # 原始信号
        'time_hr': time_hr,
        'normalized_hr': normalized_hr,         # 标准化心率
        'stage_times': annotation_times,
        'stage_values': hypnogram_values,       # 睡眠标签
        'r_peaks': np.array(r_peaks),           # R峰
        'fs': fs
    }

'''用MIT-BIH自带的R点标签计算出的心率和用find_peak()找到的R点计算出的心率是几乎一样的'''
# 数据预处理函数
def process_record_MIT(record_name):
    """处理单个记录，返回标准化IHR和睡眠阶段标签"""
    try:
        # 读取ECG信号和标注
        ecg = load_sleep_data_MIT(record_name)['ecg']

        # 读取R峰标注
        r_peaks = load_sleep_data_MIT(record_name)['r_peaks']

        # 检测R峰位置（输出为索引）
        # r_peaks = pan_tompkins_detect(ecg, FS, True)

        # 计算IBI
        ibi = np.diff(r_peaks) / 250  # MIT-BIH采样率为250Hz
        if len(ibi) < 2:
            return None, None

        # 异常值过滤（>5个MAD）-----MAD 是数据点与中位数偏差的中位数
        mad = stats.median_abs_deviation(ibi, scale='normal')
        # 保留与中位数偏差在 5×MAD 范围内的数据点，超过阈值的视为离群值
        valid_mask = np.abs(ibi - np.median(ibi)) < 5 * mad
        cleaned_ibi = ibi[valid_mask]

        # 计算标准化IHR
        ihr = 60 / cleaned_ibi
        ihr_norm = (ihr - np.mean(ihr)) / np.std(ihr)

        # 重采样到2Hz
        time_points = r_peaks[:-1][valid_mask] / 250        # 时间转换为s

        # 计算每个RR间期的中间时间点
        rr_starts = r_peaks[:-1] / 250
        rr_ends = r_peaks[1:] / 250
        time_points = (rr_starts + rr_ends) / 2  # 中点时间
        time_points = time_points[valid_mask]  # 应用有效掩码
        # 按2Hz填充到2h
        new_time = np.arange(0, TARGET_DURATION, 1 / RESAMPLE_FS)
        # 用0填充的线性插值
        '''interp_fn = interp1d(time_points, ihr_norm, kind='linear',
                             fill_value=0, bounds_error=False) '''
        # 用最近值补充
        fill_value = (ihr_norm[0], ihr_norm[-1])  # 首尾值外推
        interp_fn = interp1d(time_points, ihr_norm, kind='linear',
                             fill_value=fill_value, bounds_error=False)
        # 处理后的IHR数据
        ihr_resampled = interp_fn(new_time)


        # 读取睡眠阶段标签（假设有对应的加载函数）
        sleep_stages = load_sleep_data_MIT(record_name)['stage_values']
        # 从0 —— 到2小时每30秒的睡眠标签
        sleep_stages = sleep_stages[:int(TARGET_DURATION / 30)]

        # print(f"处理记录 {record_name} 成功")
        # print(f"IHR长度: {len(ihr_resampled)}, 有效标签数: {np.sum(sleep_stages != -1)}")

        # 最终形状调整
        ihr_resampled = ihr_resampled[:SEGMENT * SEGMENT_LENGTH]

        # 最终是分成240段，每段长度为60点
        segments = ihr_resampled.reshape(SEGMENT, SEGMENT_LENGTH)

        # 计算每个段对应的标签——————256点
        # segment_duration = SEGMENT_LENGTH / RESAMPLE_FS  # 128秒
        # labels = []
        # for i in range(SEGMENT):
        #     mid_time = i * segment_duration + segment_duration / 2  # 段中点时间
        #     label_idx = int(mid_time // 30)  # 对应30秒标签索引
        #     labels.append(sleep_stages[label_idx] if label_idx < len(sleep_stages) else -1)

        # 按30秒分段（60点）
        # 直接一一对应标签（需确保sleep_stages长度足够）
        labels = sleep_stages[:SEGMENT]

        # return segments.astype(np.float32), np.array(labels)
        return segments, labels

    except Exception as e:
        print(f"处理记录 {record_name} 时出错: {str(e)}")
        return None, None

# ========================================================================================================== #
# 读取数据集
def load_sleep_data_HAA(data_record, label_record):
    # 仅忽略特定警告
    with warnings.catch_warnings():
        warnings.simplefilter("ignore", category=RuntimeWarning)
        raw = mne.io.read_raw_edf(data_record)
    '''
    读取EDF文件时遇到的 RuntimeWarning 提示，是由于EDF文件中不同通道的 滤波参数（高通和低通滤波设置）不一致 导致的。
    MNE-Python在读取时会尝试统一这些参数，但会发出警告提示用户注意潜在的数据处理问题
    '''

    # 查看所有通道名称
    # print(f"channel_name : {raw.ch_names} \n")  # 查找ECG通道，如"ECG"、"EKG"或"ECG Lead II"

    # 提取ECG信号（假设通道名为"ECG"）
    ecg_channel = raw.copy().pick(["ECG"])
    ecg_data = ecg_channel.get_data().flatten()  # 转换为1D数组
    sfreq = ecg_channel.info["sfreq"]  # 采样频率----256Hz
    # 时间轴（单位：秒）
    time = np.arange(ecg_data.shape[0]) / sfreq

    annotations = mne.read_annotations(label_record)
    # 原始标签
    sleep_stages = annotations.description  # 原始标签示例：["Sleep stage W", "Sleep stage N1", ...]
    onesets = annotations.onset  # 标签起始时间（秒）
    duration = annotations.duration  # 持续时间（秒）

    modified_stages = [stage.replace("Sleep stage ", "") for stage in sleep_stages]
    # 结果：["W", "N1", "N2", "N3", "R"]

    # 去除无效标签
    allowed_labels = {'W', 'N1', 'N2', 'N3', 'R'}
    clean_stages = []
    clean_onesets = []
    for stage, oneset in zip(modified_stages, onesets):
        if stage in allowed_labels:
            clean_stages.append(stage)
            clean_onesets.append(oneset)

    stage_mapping = {
        'W': 0,  # Wake
        'N1': 1,  # Light
        'N2': 1,  # Light
        'N3': 2,  # Deep
        'R': 3,  # REM
    }
    hypnogram_stages = [stage_mapping.get(s) for s in clean_stages]


    return {
        'data': ecg_data,
        'label': hypnogram_stages,
        'fs': sfreq,
        'start_time': clean_onesets
        }

def process_record_HAA(data_record, label_record):
    # 提取ECG信号和采样率
    data = load_sleep_data_HAA(data_record, label_record)
    # 读取数据
    ecg_signal = data['data']           # ECG信号
    sfreq = data['fs']                  # 频率
    label = data['label']               # 睡眠标签
    label_time = data['start_time']     # 标签起始时间点 —— 绘图

    time = np.arange(len(ecg_signal)) / sfreq  # 时间轴（秒）

    # Z-score归一化
    ecg_normalized = (ecg_signal - np.mean(ecg_signal)) / np.std(ecg_signal)

    # 检测R峰位置（输出为索引）
    r_indices = pan_tompkins_detect(ecg_normalized, sfreq, False)
    # 将索引转换为时间（秒）
    r_times = r_indices / sfreq

    # 计算相邻R峰的间隔（IBI）
    ibi = np.diff(r_times)  # 单位：秒

    # 计算均值和标准差
    ibi_mean = np.mean(ibi)
    ibi_std = np.std(ibi)

    # 保留在 [mean - 5σ, mean + 5σ] 范围内的IBI
    valid_mask = np.abs(ibi - ibi_mean) <= 5 * ibi_std
    ibi_filtered = ibi[valid_mask]

    # 同步更新R峰时间（过滤后的R峰为前n-1个有效点）
    r_times_filtered = r_times[:-1][valid_mask]

    # IHR = 1 / IBI（单位：Hz，转换为bpm需乘以60）
    ihr = 1 / ibi_filtered  # 单位：次/秒

    ihr_normalized = (ihr - np.mean(ihr)) / np.std(ihr)

    # 生成目标时间轴（0到7小时，间隔0.5秒）
    new_time = np.arange(0, 7*3600, 1 / RESAMPLE_FS)

    # 创建线性插值函数（超出原始时间范围填充0）
    ihr_interp = interp1d(
        r_times_filtered,  # 原始有效R峰时间（秒）
        ihr_normalized,  # 标准化后的IHR序列
        kind="linear",  # 线性插值
        bounds_error=False,  # 允许外推
        fill_value=0.0  # 超出部分填充0
    )

    # 执行插值
    ihr_resampled = ihr_interp(new_time)

    # 验证长度（确保严格等于50400）
    ihr_resampled = np.resize(ihr_resampled, 50400)

    # 从0 —— 到7小时每30秒的睡眠标签
    sleep_labels = label[:int(7*3600 / 30)]
    sleep_label_time = label_time[:int(7*3600 / 30)]

    # 最终是分成840段，每段长度为60点
    # 按30秒分段（60点）
    # 直接一一对应标签（需确保sleep_stages长度足够）
    segments = ihr_resampled.reshape(840, SEGMENT_LENGTH)

    assert len(segments) == len(sleep_labels), "清洗后长度不一致"

    return {
        'time': time,                           # 时间轴
        'ecg': ecg_normalized,                  # 归一化后ECG信号
        'r_time': new_time,                     # R峰时间
        'ihr': ihr_resampled,                   # 归一化后IHR
        'label': sleep_labels,                  # 睡眠标签
        'label_time': sleep_label_time,         # 标签对应起始时间
        'segments': segments                    # 训练片段
    }


