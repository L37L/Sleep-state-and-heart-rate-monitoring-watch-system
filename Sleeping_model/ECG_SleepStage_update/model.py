import torch
import torch.nn as nn
import torch.nn.functional as F

# ===================================== 30s心率睡眠分期模型 ===================================== #
# 深度残差卷积模块
class ResidualConvBlock(nn.Module):
    def __init__(self, in_channels, out_channels, dilation=1):
        super().__init__()
        self.conv = nn.Sequential(
            nn.Conv1d(in_channels, out_channels, kernel_size=5,
                      padding=2 * dilation, dilation=dilation),
            nn.BatchNorm1d(out_channels),
            nn.LeakyReLU(0.1),
            nn.Dropout(0.3),
            nn.Conv1d(out_channels, out_channels, kernel_size=3,
                      padding=dilation, dilation=dilation),
            nn.BatchNorm1d(out_channels)
        )
        self.shortcut = nn.Conv1d(in_channels, out_channels, 1) if in_channels != out_channels else nn.Identity()

    def forward(self, x):
        # 残差
        return F.leaky_relu(self.conv(x) + self.shortcut(x), 0.1)

# 完整模型架构
class EnhancedSleepModel(nn.Module):
    def __init__(self, input_size=60, num_classes=4):
        super().__init__()

        # 特征提取层
        self.feature_extractor = nn.Sequential(
            ResidualConvBlock(1, 32),
            nn.MaxPool1d(2),
            ResidualConvBlock(32, 64),
            # nn.MaxPool1d(2),
            # ResidualConvBlock(32, 64),
            # nn.MaxPool1d(2),
            # ResidualConvBlock(128, 256),
            nn.AdaptiveAvgPool1d(10)  # 统一时间维度
        )

        # 时序建模层
        self.temporal_model = nn.Sequential(
            nn.LSTM(64, 32, bidirectional=True, batch_first=True),
            # TemporalAttention(64),  # LSTM输出维度是双向的2*128=256
            nn.LayerNorm(64),
            nn.Dropout(0.3),
        )

        # 分类头
        self.classifier = nn.Sequential(
            nn.Linear(64, 32),
            nn.SiLU(),
            nn.Dropout(0.4),
            nn.Linear(32, num_classes))

    def forward(self, x):
        # 输入形状: (batch, 1, 60)

        # 特征提取
        x = self.feature_extractor(x)  # (batch, 256, 10)
        x = x.permute(0, 2, 1)  # (batch, 10, 256)

        # 时序建模
        lstm_out, _ = self.temporal_model[0](x)
        temporal_feat = self.temporal_model[1](lstm_out)
        temporal_feat = self.temporal_model[2](temporal_feat)

        # 分类
        logits = self.classifier(temporal_feat.mean(dim=1))  # 全局平均池化
        return logits

# 支持动态卷积块数量的完整模型
class EnhancedSleepModel_dyno(nn.Module):
    def __init__(self, input_size=60, num_classes=4, base_channels=32, num_blocks=2, dropout_rate=0.3):
        super().__init__()

        # 动态构建特征提取层
        self.feature_layers = nn.ModuleList()
        in_channels = 1
        for i in range(num_blocks):
            out_channels = base_channels * (2 ** i)
            self.feature_layers.append(ResidualConvBlock(in_channels, out_channels))
            self.feature_layers.append(nn.MaxPool1d(2))
            in_channels = out_channels
        self.feature_layers.append(nn.AdaptiveAvgPool1d(10))
        self.feature_extractor = nn.Sequential(*self.feature_layers)

        # 时序建模层（根据最终通道数动态调整）
        lstm_input_size = in_channels
        self.temporal_model = nn.Sequential(
            nn.LSTM(lstm_input_size, lstm_input_size // 2, bidirectional=True, batch_first=True),
            nn.LayerNorm(lstm_input_size),
            nn.Dropout(dropout_rate)
        )

        # 分类头
        self.classifier = nn.Sequential(
            nn.Linear(lstm_input_size, lstm_input_size // 2),
            nn.SiLU(),
            nn.Dropout(dropout_rate),
            nn.Linear(lstm_input_size // 2, num_classes)
        )

    def forward(self, x):
        # 特征提取
        x = self.feature_extractor(x)  # (batch, C, 10)
        x = x.permute(0, 2, 1)  # (batch, 10, C)

        # 时序建模
        lstm_out, _ = self.temporal_model[0](x)
        temporal_feat = self.temporal_model[1](lstm_out)
        temporal_feat = self.temporal_model[2](temporal_feat)

        # 分类
        return self.classifier(temporal_feat.mean(dim=1))
