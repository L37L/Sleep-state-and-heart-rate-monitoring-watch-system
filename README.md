# Heart Watch - 智能心率监测与睡眠分期系统

## 项目简介
**Heart Watch** 是一个集成了硬件采集、无线传输、实时可视化及深度学习推理的完整系统。该项目通过 **STM32F407** 微控制器采集人体心率信号，利用 **HC-05 蓝牙模块** 将数据传输至 PC 端，并配合基于 **Qt** 开发的桌面应用进行实时波形显示、心率计算及基于 **LibTorch** 的睡眠阶段（WAKE, LIGHT, DEEP, REM）自动分期。

## 系统架构
系统主要分为两个部分：
1. **下位机 (STM32 Firmware)**：负责心率信号的模拟采集、初步处理、本地 OLED 显示及蓝牙串口发送。
2. **上位机 (Qt/C++ Desktop App)**：负责蓝牙数据接收、心电/心率实时绘图、数据存储及利用预训练深度学习模型进行睡眠分期预测。

## 数据集与模型训练
本项目使用的睡眠分期模型是基于公开的睡眠呼吸暂停数据集（如 **Sleep-EDF Database** 或类似 PhysioNet 数据集）进行训练和验证的。

- **数据预处理**：原始心率信号经过 30 秒或 60 秒的滑动窗口切片，并进行归一化处理。
- **特征提取**：利用深度学习模型（如 CNN 或 LSTM）自动提取心率变异性（HRV）特征。
- **分期标准**：模型输出遵循 AASM 标准，划分为：
  - **WAKE (清醒)**
  - **LIGHT (浅睡)**
  - **DEEP (深睡)**
  - **REM (快速眼动期)**
- **模型格式**：训练好的模型通过 PyTorch 导出为 `.pt` 文件（TorchScript 格式），由上位机通过 LibTorch 库直接加载并执行推理。

## 主要特性
- **实时波形可视化**：使用 `QCustomPlot` 动态展示心电原始信号和历史心率趋势。
- **深度学习推理**：集成 **LibTorch** (PyTorch C++ 接口)，通过预训练的 `sleep_stage_model.pt` 模型实时预测用户的睡眠阶段。
- **蓝牙无线连接**：支持蓝牙设备搜索、配对及全双工数据通信。
- **趣味化UI设计**：采用宝可梦（Pokémon）主题图标，界面友好直观。
- **本地化显示**：STM32 硬件端配备 0.96 寸 OLED 屏，实时显示本地采集状态。

## 硬件配置与引脚连接
- **核心板**：STM32F407VET6 (天空星系列)
- **心率传感器**：Pulse Sensor
- **显示屏**：0.96 寸 IIC OLED (SSD1306)
- **蓝牙模块**：HC-05
- **其他**：按键、LED 指示灯

### 引脚连接详情
| 模块 | 模块引脚 | STM32 引脚 | 备注 |
| :--- | :--- | :--- | :--- |
| **Pulse Sensor** | Signal | **PA1** | ADC1_Channel_1 |
| | VCC/GND | 3.3V/GND | |
| **HC-05 蓝牙** | TXD | **PA10** | USART1_RX |
| | RXD | **PA9** | USART1_TX |
| | VCC/GND | 5V/GND | |
| **OLED (I2C)** | SCL | **PB6** | 软件 IIC 时钟 |
| | SDA | **PB7** | 软件 IIC 数据 |
| | VCC/GND | 3.3V/GND | |

## 环境配置指南

### 上位机 (PC 端)
1. **Qt 框架**：
   - 版本：Qt 5.14.2
   - 编译器：MSVC 2017 64-bit (必须为 64 位以兼容 LibTorch)
2. **LibTorch**：
   - 版本：推荐使用官方 [LibTorch (CPU版)](https://pytorch.org/get-started/locally/)。
   - 配置：将解压后的 `libtorch` 路径添加至系统的环境变量，或在 `CMakeLists.txt` 中指定 `Torch_DIR`。
3. **构建步骤**：
   - 使用 Qt Creator 打开 `Android_visualization/ble_model_HC05/CMakeLists.txt`。
   - 配置 CMake 项目，确保找到 LibTorch 路径。
   - 编译运行。

### 下位机 (STM32 端)
1. **IDE**：Keil MDK-ARM V5。
2. **固件库**：STM32F4xx 标准外设库。
3. **编译烧录**：
   - 使用 Keil MDK 打开 `STM32_software` 下的工程。
   - 编译并使用 ST-Link 或串口下载线烧录至开发板。

## 目录结构
```text
Heart_Watch/
├── Android_visualization/       # Qt 上位机工程
│   ├── ble_model_HC05/          # 核心源代码
│   │   ├── libtorch/            # LibTorch 库文件 (需自行配置)
│   │   ├── sleep_stage_model.pt # 预训练睡眠分期模型
│   │   ├── widget.cpp/h         # 主窗口逻辑
│   │   ├── sleep_stage.cpp/h    # 睡眠分析模块
│   │   └── model.h              # 模型加载与推理封装
├── STM32_software/              # STM32 下位机源码
│   └── STM32F407_ProjectTemplate/ # Keil 工程模板
├── Android_vision.png           # 上位机界面截图
└── Pulse Sensor使用说明书V7.pdf   # 传感器参考资料
```

## 界面展示
项目上位机界面如下所示，包含蓝牙连接管理、心率实时数值、动态波形图及历史趋势图。
![上位机界面](Android_vision.png)

## 快速上手
1. **下位机部署**：使用 Keil MDK 打开 `STM32_software` 下的工程，编译并烧录至 STM32 开发板。
2. **硬件连接**：
   - Pulse Sensor 连接至 STM32 ADC 引脚。
   - HC-05 蓝牙模块连接至 UART 串口。
3. **上位机运行**：
   - 确保已正确配置 LibTorch 路径。
   - 使用 Qt Creator 打开 `Android_visualization/ble_model_HC05` 文件夹下的 `CMakeLists.txt`。
   - 编译运行后，点击“搜索”查找蓝牙设备，选择 HC-05 并点击“连接”。
4. **开始监测**：连接成功后，系统将自动开始接收数据并显示波形，点击“睡眠分析”可查看实时分期结果。

## 许可证
本项目采用 MIT 许可证。详见 [LICENSE](LICENSE) 文件。