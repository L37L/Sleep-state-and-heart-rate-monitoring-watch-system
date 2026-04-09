import numpy as np
import matplotlib.pyplot as plt
from sklearn.metrics import confusion_matrix, classification_report, roc_curve, auc
from sklearn.preprocessing import label_binarize
import seaborn as sns
from tqdm import tqdm
from torch.utils.data import Dataset, DataLoader
import os
from model import *

save_dir = "loss_curves"  # 新文件夹名称

# 创建保存目录（如果不存在）
os.makedirs(save_dir, exist_ok=True)

# ===================== 绘图函数 =====================
def plot_sleep_data(data_dict, total_hours=2, figsize=(15, 8)):
    """
    绘制睡眠数据分析图
    Parameters:
        data_dict (dict): load_sleep_data函数返回的数据字典
        total_hours (int): 显示的总时长（小时）
        figsize (tuple): 图像尺寸
    """
    plt.figure(figsize=figsize)

    # ---------- 子图1：归一化瞬时心率 ----------
    ax1 = plt.subplot(2, 1, 1)
    ax1.plot(data_dict['time_hr'], data_dict['normalized_hr'],
             color='#2c7bb6', linewidth=0.8)
    ax1.set_xlabel('Time(h)')
    ax1.set_ylabel('Normalized ECG-derived\ninstantaneous heart rate', fontsize=10)
    ax1.set_ylim(-5, 5)
    ax1.set_xlim(0, total_hours)
    ax1.grid(axis='y', linestyle='--', alpha=0.7)

    # ---------- 子图2：睡眠分期曲线图 ----------
    ax2 = plt.subplot(2, 1, 2, sharex=ax1)

    # 生成阶梯曲线数据
    x = np.append(data_dict['stage_times'], total_hours)
    y = np.append(data_dict['stage_values'], data_dict['stage_values'][-1])

    # 绘制曲线
    ax2.step(x, y, where='post', color='#2c7bb6', linewidth=1.2)

    # 设置纵轴标签
    stage_labels = ['Wake', 'Light', 'Deep', 'REM']
    ax2.set_yticks([0, 1, 2, 3])
    ax2.set_yticklabels(stage_labels, fontsize=9)
    ax2.set_ylim(-0.5, 3.5)

    # 图形修饰
    ax2.set_ylabel('Sleep Stage', fontsize=10)
    ax2.set_xlabel('Time in hours', fontsize=10)
    ax2.grid(axis='y', linestyle='--', alpha=0.5)

    plt.tight_layout()
    plt.show()

# ======================================== 绘图函数 2 ==========================================
def data_plot(data_dict, figsize=(16, 11)):
    plt.figure(figsize=figsize)
    # ==================================== 标准化IHR =====================================
    ax1 = plt.subplot(2, 1, 1)
    ax1.plot(data_dict['r_time'], data_dict['ihr'], label="Normalized IHR")
    ax1.set_xlabel("Time (s)")
    ax1.set_title("Normalized IHR Instantaneous Heart Rate (Standardized)")
    ax1.legend(loc="upper right")

    # ==================================== 睡眠标签阶梯图 ================================
    ax2 = plt.subplot(2, 1, 2, sharex=ax1)
    # 生成阶梯曲线数据
    x = np.append(data_dict['label_time'], data_dict['label_time'][-1])
    y = np.append(data_dict['label'], data_dict['label'][-1])

    # 绘制曲线
    ax2.step(x, y, where='post', color='#2c7bb6', linewidth=1.2)

    # 设置纵轴标签
    stage_labels = ['Wake', 'Light', 'Deep', 'REM']
    ax2.set_yticks([0, 1, 2, 3])
    ax2.set_yticklabels(stage_labels, fontsize=9)
    ax2.set_ylim(-0.5, 3.5)

    # 图形修饰
    ax2.set_title('Sleep Stage', fontsize=10)
    ax2.set_xlabel('Time in sec', fontsize=10)
    ax2.grid(axis='y', linestyle='--', alpha=0.5)
    plt.show()

# ========== 迭代训练图表 ==========
def draw_epoch_train(train_losses, test_losses, epoch):
    # ========== 绘制动态更新图表 ==========
    plt.figure(figsize=(10, 5))
    plt.plot(train_losses, label='Training Loss', color='blue', linewidth=2)
    plt.plot(test_losses, label='Validation Loss', color='red', linewidth=2, linestyle='--')

    plt.title(f'Epoch {epoch + 1} - Loss Curve')
    plt.xlabel('Epochs')
    plt.ylabel('Loss')
    plt.legend()
    plt.grid(True, alpha=0.3)

    # 自动调整坐标轴范围
    plt.xlim(0, epoch + 1)
    max_loss = max(max(train_losses), max(test_losses))
    plt.ylim(0, max_loss * 1.1)

    plt.tight_layout()
    plt.pause(1)  # 短暂暂停显示图表
    plt.close()


# ========== 最终训练图表 ==========
def draw_final_train(train_losses, test_losses, test_accs, i):
    # ========== 最终保存图表 ==========
    plt.figure(figsize=(10, 9))
    # plt.plot(train_losses, label='Training Loss', marker='o', markevery=5)
    # plt.plot(test_losses, label='Test Loss', marker='s', markevery=5)

    ax1 = plt.subplot(2, 1, 1)
    ax1.plot(train_losses, label='Training Loss')
    ax1.plot(test_losses, label='Test Loss')

    # 标注关键点
    min_val_idx = np.argmin(test_losses)
    ax1.scatter(min_val_idx, test_losses[min_val_idx],
                s=100, facecolors='none', edgecolors='r',
                label=f'Best Val Loss: {test_losses[min_val_idx]:.4f}')

    ax1.set_title('Training Process Loss Curve')
    ax1.set_xlabel('Epochs')
    ax1.set_ylabel('Cross Entropy Loss')
    ax1.legend()
    ax1.grid(True)

    ax2 = plt.subplot(2, 1, 2)
    ax2.plot(test_accs, label='Test Acc')

    ax2.set_title('Test Accuracy')
    ax2.set_xlabel('Epochs')
    ax2.set_ylabel('Predict Accuracy')
    ax2.grid(True)

    # 保存图片，文件名包含序号
    filename = os.path.join(save_dir, f'loss_curve_{i + 1}.png')
    plt.savefig(filename, dpi=300, bbox_inches='tight')

    plt.show(block=False)  # 非阻塞显示
    plt.pause(5)  # 暂停5秒
    plt.close()  # 关闭当前图表


# ================================== 模型评估 ===================================== #
def evaluate_model(val_dataset, batch_size=16, num_classes=4):
    device = torch.device('cuda' if torch.cuda.is_available() else 'cpu')
    model = EnhancedSleepModel().to(device)
    model.load_state_dict(torch.load("best_model.pth"))

    # 加载验证数据
    val_loader = DataLoader(val_dataset, batch_size=batch_size, shuffle=False)

    sample_seg, sample_lbl = next(iter(val_loader))
    print(f"验证集批次形状: segments={sample_seg.shape}, labels={sample_lbl.shape}")
    print(f"验证样本数: {len(val_dataset)}")
    # 确保模型在评估模式
    model.eval()

    # 初始化存储容器
    all_labels = []
    all_preds = []
    all_probs = []
    val_loss = 0.0
    total = 0
    correct = 0
    criterion = nn.CrossEntropyLoss()

    with torch.no_grad():
        for batch_signals, batch_labels in tqdm(val_loader, desc="Evaluating"):
            # 数据预处理
            inputs = batch_signals.to(device)
            labels = batch_labels.to(device)

            # 前向传播
            outputs = model(inputs)
            loss = criterion(outputs, labels)
            val_loss += loss.item()

            # 获取预测结果和概率
            _, preds = torch.max(outputs, 1)
            correct += (preds == labels).sum().item()
            total += labels.numel()

            # 收集数据
            all_labels.append(labels.cpu().numpy())
            all_preds.append(preds.view(-1).cpu().numpy())
            all_probs.append(outputs.view(-1, num_classes).cpu().numpy())

    # 合并所有结果
    all_labels = np.concatenate(all_labels)
    all_preds = np.concatenate(all_preds)
    all_probs = np.concatenate(all_probs)
    val_loss /= len(val_loader)
    val_acc = correct / total

    # 打印基础指标
    print(f"\nval Loss: {val_loss:.4f}")
    print(f"\nval Acc: {val_acc:.4f}")
    print(classification_report(all_labels, all_preds, target_names=['Wake', 'LIGHT', 'DEEP', 'REM']))

    # 新增指标计算
    from sklearn.metrics import f1_score, cohen_kappa_score

    mf1 = f1_score(all_labels, all_preds, average='macro')  # Macro-F1
    kappa = cohen_kappa_score(all_labels, all_preds)  # Kappa系数

    print(f"\nMacro-F1: {mf1:.4f}")
    print(f"Cohen's Kappa: {kappa:.4f}")

    # 计算原始混淆矩阵
    cm = confusion_matrix(all_labels, all_preds)

    # 计算行归一化百分比矩阵（每个真实类别的样本中，被预测为各子类的比例）
    cm_percent = np.zeros_like(cm, dtype=float)
    for i in range(cm.shape[0]):
        total = cm[i].sum()  # 真实类别i的总样本数
        if total != 0:
            cm_percent[i] = (cm[i] / total) * 100  # 转换为百分比（%）
        else:
            cm_percent[i] = 0  # 避免除零错误（理论上验证集不会出现）
    # 生成带%符号的注释矩阵（关键修复：将数值转为字符串，如 "80%"）
    annot_percent = np.array(
        [[f"{val:.0f}%" for val in row] for row in cm_percent],  # 格式化为字符串
        dtype=object  # 确保数组元素是字符串
    )

    # -------------------- 图1：原始计数混淆矩阵 --------------------
    plt.figure()
    ax1 = plt.subplot(1, 2, 1)
    sns.heatmap(
        cm,
        annot=True,  # 显示数值
        fmt="d",  # 整数格式
        cmap="Blues",
        linewidths=0.5,  # 格子边框宽度
        cbar_kws={"label": "Count"},  # 颜色条标签
        xticklabels=["Wake", "LIGHT", "DEEP", "REM"],
        yticklabels=["Wake", "LIGHT", "DEEP", "REM"]
    )
    ax1.set_title("Confusion Matrix (Prediction Counts)", fontsize=14, pad=20)
    ax1.set_xlabel("Predicted Label", fontsize=12)
    ax1.set_ylabel("True Label", fontsize=12)

    # -------------------- 图2：行归一化百分比混淆矩阵 --------------------
    ax2 = plt.subplot(1,2,2)
    sns.heatmap(
        cm_percent,
        annot=annot_percent,  # 显示百分比
        fmt="",  # 关键修复：字符串注释不需要格式代码，必须设为空字符串
        cmap="Blues",
        linewidths=0.5,
        cbar_kws={"label": "Percentage (%)"},  # 颜色条标签
        xticklabels=["Wake", "LIGHT", "DEEP", "REM"],
        yticklabels=["Wake", "LIGHT", "DEEP", "REM"],
        vmin=0, vmax=100  # 百分比范围固定0-100，颜色梯度更准确
    )
    ax2.set_title("Confusion Matrix (Row-wise Percentage)", fontsize=14, pad=20)
    ax2.set_xlabel("Predicted Label", fontsize=12)
    ax2.set_ylabel("True Label", fontsize=12)
    plt.tight_layout()

    # 2. ROC曲线
    plt.figure()
    # 二值化标签
    y_val_bin = label_binarize(all_labels, classes=range(num_classes))
    # 计算每个类别的ROC曲线
    fpr = dict()
    tpr = dict()
    roc_auc = dict()
    for i in range(num_classes):
        fpr[i], tpr[i], _ = roc_curve(y_val_bin[:, i], all_probs[:, i])
        roc_auc[i] = auc(fpr[i], tpr[i])

    # 绘制所有类别
    colors = ['blue', 'green', 'red', 'cyan']
    for i, color in zip(range(num_classes), colors):
        plt.plot(fpr[i], tpr[i], color=color, lw=2,
                 label='ROC curve of class {0} (area = {1:0.2f})'
                       ''.format(i, roc_auc[i]))

    plt.plot([0, 1], [0, 1], 'k--', lw=2)
    plt.xlim([0.0, 1.0])
    plt.ylim([0.0, 1.05])
    plt.xlabel('False Positive Rate')
    plt.ylabel('True Positive Rate')
    plt.title('ROC Curve for Multi-class')
    plt.legend(loc="lower right")

    # 3. 样本预测对比
    plt.figure()
    # 创建两个子图（上下排列）
    ax1 = plt.subplot(2, 1, 1)
    ax2 = plt.subplot(2, 1, 2)

    # 生成时间轴（单位：小时）
    total_samples = 150  # 要显示的样本数
    epoch_duration = 30  # 每个样本代表30秒
    time_points = np.arange(total_samples) * epoch_duration / 3600  # 转换为小时

    # 第一个子图：真实标签阶梯图
    ax1.step(
        time_points,
        all_labels[0:150],
        where='post', color='#2c7bb6', linewidth=1.2
    )

    # 第二个子图：预测结果阶梯图
    ax2.step(
        time_points,
        all_preds[0:150],
        where='post', color='#2c7bb6', linewidth=1.2
    )

    stage_labels = ['Wake', 'LIGHT', 'DEEP', 'REM']
    ax1.set_yticks([0, 1, 2, 3])
    ax1.set_yticklabels(stage_labels, fontsize=9)
    ax1.set_ylim(-0.5, 3.5)

    # 图形修饰
    ax1.set_xlabel('Time in hours', fontsize=10)
    # ax1.grid(axis='y', linestyle='--', alpha=0.5)
    ax1.set_title('(a)')

    ax2.set_yticks([0, 1, 2, 3])
    ax2.set_yticklabels(stage_labels, fontsize=9)
    ax2.set_ylim(-0.5, 3.5)

    # 图形修饰
    ax2.set_xlabel('Time in hours', fontsize=10)
    # ax2.grid(axis='y', linestyle='--', alpha=0.5)
    ax2.set_title('(b)')

    # ---------- 统一横坐标刻度 ----------
    for ax in [ax1, ax2]:
        # 计算最大小时数（取整到0.5小时的倍数）
        max_hours = np.ceil(time_points[-1] * 2) / 2
        # 设置刻度间隔为0.5小时（30分钟）
        ax.set_xticks(np.arange(0, max_hours + 0.5, 0.5))
        # 格式化刻度标签（例如1.5显示为"1.5"）
        ax.xaxis.set_major_formatter(plt.FuncFormatter(lambda x, _: f"{x:.1f}"))
        ax.set_xlim(0, time_points[-1])  # 确保坐标轴范围匹配数据

    plt.tight_layout()
    plt.show()


def export_model(my_model):
    # 初始化并加载训练好的权重
    model = my_model
    model.load_state_dict(torch.load("best_model.pth"))
    model.eval()

    # 示例输入（与训练时一致）
    example_input = torch.randn(1, 1, 60)  # 形状 (1, 1, 60)

    # 转换为TorchScript
    traced_model = torch.jit.trace(model, example_input)
    traced_model.save("sleep_stage_model.pt")
