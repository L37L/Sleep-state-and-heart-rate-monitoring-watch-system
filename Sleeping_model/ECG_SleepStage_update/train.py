import torch.optim as optim
import json
from torch.optim.lr_scheduler import CosineAnnealingLR
from copy import deepcopy
from sklearn.model_selection import KFold
from torch.utils.data import Dataset, DataLoader, Subset
from itertools import product
from torch.optim.lr_scheduler import StepLR, CosineAnnealingLR, ReduceLROnPlateau

from processing import *
from evaluate import *
from model import *

# ============================================ 早停机制 ============================================
class EarlyStopping:
    def __init__(self, patience=5, delta=0, path='best_model.pth'):
        """
        Args:
            patience (int): 允许的连续不提升轮次（默认5）
            delta (float):  认为指标提升有意义的最小变化（如0.001）
            path (str):     最佳模型保存路径
        """
        self.patience = patience
        self.delta = delta
        self.path = path
        self.counter = 0
        self.best_score = None
        self.early_stop = False

    def __call__(self, val_acc, model):
        if self.best_score is None:
            self.best_score = val_acc
            self.save_checkpoint(model)
        elif val_acc < self.best_score + self.delta:  # 没有提升
            self.counter += 1
            print(f'EarlyStopping counter: {self.counter}/{self.patience}')
            if self.counter >= self.patience:
                self.early_stop = True
        else:  # 有提升
            self.best_score = val_acc
            self.save_checkpoint(model)
            self.counter = 0

    def save_checkpoint(self, model):
        torch.save(model.state_dict(), self.path)
        print(f"Best model saved to {self.path}")

# =================================================================================================================
# k折训练函数
def k_fold_train(full_dataset, k=5, epochs=200, batch_size=16):
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    # 初始化KFold
    kfold = KFold(n_splits=k, shuffle=True, random_state=42)

    results = []

    select_acc = 0
    select_fold = 0
    for fold, (train_idx, val_idx) in enumerate(kfold.split(full_dataset)):
        print(f"\n=== Fold {fold + 1}/{k} ===")

        # 创建训练集和验证集的Subset
        train_subset = Subset(full_dataset, train_idx)
        test_subset = Subset(full_dataset, val_idx)

        train_loader = DataLoader(train_subset, batch_size=batch_size, shuffle=True)
        test_loader = DataLoader(test_subset, batch_size=batch_size)

        sample_seg, sample_lbl = next(iter(train_loader))
        print(f"训练集批次形状: segments={sample_seg.shape}, labels={sample_lbl.shape}")
        print(f"训练样本数: {len(train_subset)}, 测试样本数: {len(test_subset)}")

        model = EnhancedSleepModel().to(device)
        optimizer = torch.optim.Adam(model.parameters(), lr=1e-4, weight_decay=1e-3)
        scheduler = StepLR(optimizer, step_size=20, gamma=0.1)
        criterion = nn.CrossEntropyLoss()
        # 初始化早停机制
        early_stopping = EarlyStopping(patience=10, path='best_model.pth')

        best_acc = 0.0
        test_losses = []
        train_losses = []
        test_accs = []
        for epoch in range(epochs):
            # 训练阶段
            model.train()
            train_loss = 0.0
            for signals, labels in tqdm(train_loader, desc=f"Epoch {epoch + 1}"):
                signals = signals.float().to(device)
                labels = labels.long().to(device)

                # 数据增强（在线添加噪声）
                if model.training:
                    signals += torch.randn_like(signals) * 0.05

                optimizer.zero_grad()
                outputs = model(signals)
                loss = criterion(outputs, labels)
                loss.backward()
                # nn.utils.clip_grad_norm_(model.parameters(), 1.0)  # 梯度裁剪
                optimizer.step()
                train_loss += loss.item() * signals.size(0)
            # 验证阶段
            model.eval()
            test_loss = 0.0
            correct = 0
            total = 0
            with torch.no_grad():
                for signals, labels in test_loader:
                    signals = signals.float().to(device)
                    labels = labels.long().to(device)

                    outputs = model(signals)
                    loss = criterion(outputs, labels)
                    test_loss += loss.item() * signals.size(0)

                    _, predicted = torch.max(outputs, 1)
                    correct += (predicted == labels).sum().item()
                    total += labels.size(0)
            # 打印统计信息
            train_loss /= len(train_subset)
            train_losses.append(train_loss)
            test_loss /= len(test_subset)
            test_acc = correct / total
            test_losses.append(test_loss)
            test_accs.append(test_acc)

            # scheduler.step()

            print(f"Epoch {epoch + 1:3d} | "
                  f"Train Loss: {train_loss:.4f} | "
                  f"Test Loss: {test_loss:.4f} | "
                  f"Test Acc: {test_acc:.2%}")

            # 保存最佳模型
            if test_acc > best_acc:
                best_acc = test_acc
                best_model = deepcopy(model.state_dict())
                print("\nGet the new best model!")

            early_stopping(test_acc, model)
            if early_stopping.early_stop:
                print("早停触发，停止训练！")
                break

        # 保存本折最佳结果
        results.append(best_acc)
        print(f"Best acc : {best_acc:.2%}")

        if best_acc > select_acc:
            select_acc = best_acc
            torch.save(model.state_dict(), "best_model.pth")
            select_fold = fold
        # 输出训练过程
        draw_final_train(train_losses, test_losses, test_accs, fold)

    print(f"the No.{select_fold+1} get the best acc : {select_acc:.2%}")
    return results

# ================================================= 参数搜索 ======================================================= #
# 超参数搜索空间
param_grid = {
    "learning_rate": [1e-4, 3e-5],       # 学习率
    "batch_size": [16, 32],              # 批大小
    "base_channels": [32, 64],           # 初始通道数
    "num_blocks": [2, 3],                # 卷积块数量（新增）
    "weight_decay": [1e-4, 1e-5],         # 权重衰减
    "dropout_rate": [0.3, 0.4]           # Dropout比例
}

# 参数搜索主函数
def hyperparam_search(train_loader, val_loader,  param_grid, num_epochs=50, save_dir="best_model"):
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    best_acc = 0.0
    best_params = None
    best_model_state = None

    # 遍历所有参数组合
    params_combinations = [dict(zip(param_grid.keys(), values))
                           for values in product(*param_grid.values())]

    """
        product(*param_grid.values()) 是从 param_grid 的所有值（即每个参数的取值列表）中生成所有可能的组合。
        product 是 itertools.product 函数，它生成的是笛卡尔积，即所有可能的参数组合。
    """

    for params in params_combinations:
        print(f"\n=== Testing Params: {params} ===")

    # 初始化模型与优化器
        model = EnhancedSleepModel_dyno(
            base_channels=params['base_channels'],
            num_blocks=params['num_blocks'],
            dropout_rate=params['dropout_rate']
        ).to(device)
        optimizer = torch.optim.Adam(
            model.parameters(),
            lr=params['learning_rate'],
            weight_decay=params['weight_decay']
        )
        criterion = nn.CrossEntropyLoss()

        # 训练循环
        for epoch in range(num_epochs):
            model.train()
            for signals, labels in tqdm(train_loader, desc=f"Epoch {epoch + 1}"):
                signals = signals.float().to(device)
                labels = labels.long().to(device)

                optimizer.zero_grad()
                outputs = model(signals)
                loss = criterion(outputs, labels)
                loss.backward()
                optimizer.step()

            # 验证阶段
            model.eval()
            correct, total = 0, 0
            with torch.no_grad():
                for signals, labels in val_loader:
                    signals = signals.float().to(device)
                    labels = labels.long().to(device)
                    outputs = model(signals)
                    correct += (outputs.argmax(1) == labels).sum().item()
                    total += labels.size(0)
            val_acc = correct / total
            print(f"Acc: {val_acc:.2%}")

            if val_acc > best_acc:
                best_acc = val_acc
                best_params = params
                best_model_state = deepcopy(model.state_dict())
                print(f"New Best! Acc: {best_acc:.2%}")

    # 保存最佳结果
    # torch.save(best_model_state, f"{save_dir}/best_model.pth")
    # with open(f"{save_dir}/best_params.json", "w") as f:
    #     json.dump(best_params, f, indent=2)
    # print(f"\n=== Best Config Saved ===")
    return best_params, best_model_state