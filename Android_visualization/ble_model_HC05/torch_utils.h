#ifndef TORCH_UTILS_H
#define TORCH_UTILS_H
#pragma execution_character_set("utf-8")

#undef slots
#include <torch/torch.h>
#include <torch/script.h>
#define slots Q_SLOTS
#include <QVector>
#include <QString>
#include <stdint.h>
#include <QMap>


// 将心率信号向量转换为Torch张量
inline torch::Tensor heartrate_to_tensor(const QVector<float>& signal) {
    // 转换为 (1, 1, 60) 形状
    torch::Tensor tensor = torch::from_blob(
        const_cast<float*>(signal.constData()),
        {1, 1, 60},
        torch::kFloat32
    ).clone(); // 确保数据独立

    // 归一化（假设训练时已做Z-Score归一化）
    float mean = tensor.mean().item<float>();
    float std = tensor.std().item<float>() + 1e-8;
    tensor = (tensor - mean) / std;

    return tensor;
}

// 将模型输出转换为可读标签
inline QString tensor_to_label(const torch::Tensor& output) {
    int32_t pred_class = output.argmax(1).item<int32_t>();
    QMap<int, QString> class_map = {
        {0, "WAKE"},
        {1, "LIGHT"},
        {2, "DEEP"},
        {3, "REM"}
    };
    return class_map.value(pred_class, "UNKNOWN");
}

#endif // TORCH_UTILS_H
