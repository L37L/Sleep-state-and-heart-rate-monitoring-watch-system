from scipy.signal import find_peaks, butter, lfilter, filtfilt, sosfiltfilt
import numpy as np
import matplotlib.pyplot as plt

# =================================Pan-Tompkins算法检测R峰 =====================================
def pan_tompkins_detect(ecg_signal, fs, plot=False):
    """
    Pan-Tompkins R 波检测算法
    :param ecg_signal: ECG信号（1D数组）
    :param fs: 采样率（Hz）
    :param plot: 是否可视化中间过程
    :return: R峰位置的索引数组
    """
    # 1. 带通滤波 (0.5-40 Hz)
    bpf_ecg = bandpass_filter(ecg_signal, fs, lowcut=0.5, highcut=40.0)

    # 2. 微分
    differentiated = np.diff(bpf_ecg, append=0)  # 末尾补零保持长度一致

    # 3. 平方
    squared = differentiated ** 2

    # 4. 滑动窗口积分（窗口宽度约150 ms）
    window_width = int(0.15 * fs)  # 150 ms窗口
    integrated = moving_window_integrate(squared, window_width)

    # 5. 自适应阈值检测R峰
    r_peaks = adaptive_threshold_detection(integrated, fs)

    # 可视化中间信号
    if plot:
        plot_pan_tompkins_steps(ecg_signal, bpf_ecg, differentiated, squared, integrated, r_peaks, fs)

    return r_peaks

def bandpass_filter(signal, fs, lowcut=0.5, highcut=40.0, order=2):
    """带通滤波器 (Butterworth)"""
    nyquist = 0.5 * fs
    low = lowcut / nyquist
    high = highcut / nyquist
    sos = butter(order, [low, high], btype='bandpass', output='sos')
    return sosfiltfilt(sos, signal)  # 更高效的零相移滤波

def moving_window_integrate(signal, window_width):
    """滑动窗口积分"""
    cumsum = np.cumsum(np.pad(signal, (window_width//2, window_width//2), mode='edge'))
    return (cumsum[window_width:] - cumsum[:-window_width]) / window_width

def adaptive_threshold_detection(signal, fs, ref_period=0.2):
    candidate_peaks, _ = find_peaks(signal, distance=int(0.4 * fs))
    values = signal[candidate_peaks]

    # 初始化阈值
    SPKI = np.median(values[values > np.median(values)])
    NPKI = np.median(values[values <= np.median(values)])
    threshold_I1 = NPKI + 0.3 * (SPKI - NPKI)

    # 批量筛选信号峰和噪声峰
    signal_mask = values > threshold_I1
    signal_peaks = candidate_peaks[signal_mask]
    noise_peaks = candidate_peaks[~signal_mask]

    # 动态更新阈值（向量化计算）
    if len(signal_peaks) > 0:
        SPKI = 0.125 * np.mean(signal[signal_peaks]) + 0.875 * SPKI
    if len(noise_peaks) > 0:
        NPKI = 0.125 * np.mean(signal[noise_peaks]) + 0.875 * NPKI

    # 漏检峰回溯（优化为批量操作）
    valid_peaks = []
    for peak in signal_peaks:
        valid_peaks.append(peak)
    return np.array(valid_peaks)

# =========================== 信号处理结果绘图函数 ===============================
def plot_pan_tompkins_steps(raw, bpf, diff, squared, integrated, r_peaks, fs):
    """可视化中间信号"""
    time = np.arange(len(raw)) / fs
    fig, axs = plt.subplots(5, 1, figsize=(15, 10), sharex=True)

    axs[0].plot(time[0:2500], raw[0:2500])
    axs[0].set_title("Raw ECG Signal")

    axs[1].plot(time[0:2500], bpf[0:2500])
    axs[1].set_title("Bandpass Filtered (0.5-40 Hz)")

    axs[2].plot(time[0:2500], diff[0:2500])
    axs[2].set_title("Differentiated")

    axs[3].plot(time[0:2500], squared[0:2500])
    axs[3].set_title("Squared")

    axs[4].plot(time[0:2500], integrated[0:2500])
    axs[4].scatter(time[r_peaks[0:10]], integrated[r_peaks[0:10]], c='r', marker='x', label="R Peaks", s=100)
    axs[4].set_title("Integrated with R Peaks")
    axs[4].set_xlabel("Time (s)")

    plt.tight_layout()
    plt.show()