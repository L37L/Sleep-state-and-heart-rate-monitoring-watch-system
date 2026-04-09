# Sleeping_model 数据集与仿真说明

本目录包含了用于训练睡眠分期模型的原始数据集、数据预处理脚本以及算法仿真相关文件。

## 1. 数据集概览

本项目综合利用了多个公开的生理信号数据库，用于心率变异性（HRV）分析和睡眠阶段分类模型的训练。

### 1.1 MIT-BIH Polysomnographic Database
- **路径**: `ECG_SleepStage_update/mit-bih-polysomnographic-database-1.0.0/`
- **来源**: PhysioNet
- **简介**: 该数据库包含波士顿 Beth Israel 医院睡眠实验室收集的 16 位受试者的多导睡眠监测记录。
- **数据用途**: 提供心电（ECG）信号以及与之对应的睡眠阶段标注（W, 1, 2, 3, 4, REM）。

### 1.2 Haaglanden Medisch Centrum (HMC) Sleep Staging Database
- **路径**: `ECG_SleepStage_update/haaglanden-medisch-centrum-sleep-staging-database-1.1/`
- **来源**: PhysioNet
- **简介**: 包含来自 HMC 的 154 个受试者的 PSG 记录，本项目选取了部分记录用于增强模型的泛化能力。
- **数据用途**: 提取心率特征并映射到标准的睡眠分期标签。

### 1.3 MIT-BIH Arrhythmia Database
- **路径**: `Fangzhen/mit-bih-arrhythmia-database-1.0.0/`
- **来源**: PhysioNet
- **简介**: 全球公认的心律失常标准测试数据库。
- **数据用途**: 在 `Fangzhen` (仿真) 目录下，主要用于心电信号预处理算法（如滤波、R波检测）的算法验证和滤波器性能评估。

## 2. 数据处理流程 (`processing.py`)

数据集的预处理是模型训练的关键步骤，主要包括：
- **心率提取**: 利用 Pan-Tompkins 算法或其他峰值检测算法从 ECG 信号中提取 R 峰。
- **重采样**: 将非均匀的心率序列重采样为固定频率（如 2Hz）。
- **滑动窗口**: 将连续的心率序列切割为固定长度的片段（例如 240 个片段，每个片段包含 60 个采样点）。
- **标准化**: 应用 Z-score 标准化处理心率数值，消除个体差异。
- **标签映射**: 将复杂的睡眠标注简化为四类（WAKE, LIGHT, DEEP, REM）。

## 3. 算法仿真 (`Fangzhen`)

该目录下包含了 MATLAB 和 Simulink 相关文件：
- **`EGC.mlx`**: 心电信号分析的交互式脚本。
- **`filter_design.fda`**: 滤波器设计文件，用于生成 C 语言实现的滤波器系数。
- **`filter_*.m`**: 不同频率特征的滤波器实现（高通、低通、陷波器），这些算法后续已移植到 STM32 下位机中。

## 4. 模型产出
经过训练，模型最终导出为：
- `best_model.pth`: PyTorch 原始状态字典。
- `sleep_stage_model.pt`: 用于 C++ (LibTorch) 部署的 TorchScript 序列化模型。
- `EnhancedSleepModel.onnx`: 用于其他推理框架的通用模型格式。