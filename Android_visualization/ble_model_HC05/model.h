#ifndef MODEL_H
#define MODEL_H


#include <QApplication>
#include <QDebug>
#include <QFile>

#undef slots
#include "torch_utils.h"
#define slots Q_SLOTS

class SleepStageClassifier {
public:
    SleepStageClassifier(const QString& model_path) {
        try {
            // 加载模型（强制CPU模式）
            m_module = torch::jit::load(model_path.toStdString(), torch::kCPU);
            m_module.eval();
        } catch (const c10::Error& e) {
            qFatal("The model is loaded failed: %s", e.what());
        }
    }

    QString predict(const QVector<float>& heart_rate) {
        // 输入检查
        if (heart_rate.size() != 60) {
            qWarning("The input must have 60 points");
            return "Invalid input";
        }

        // 转换为张量
        torch::Tensor input = heartrate_to_tensor(heart_rate);

        // 执行推理
        std::vector<torch::jit::IValue> inputs;
        inputs.push_back(input);
        torch::Tensor output = m_module.forward(inputs).toTensor();

        // 转换为可读标签
        return tensor_to_label(output);
    }

private:
    torch::jit::script::Module m_module;
};
#endif // MODEL_H

// 示例
//int main(int argc, char *argv[]) {
//    QApplication app(argc, argv);

//    // 初始化分类器
//    SleepStageClassifier classifier("model/sleep_stage_model.pt");

//    // 模拟输入数据（60个心率值）
//    QVector<float> sample_input = {
//        72.1, 71.8, 70.5, 69.3, 68.9, 67.2,  // 示例数据
//        // ... 共60个数据点 ...
//        65.4, 66.0, 66.2
//    };

//    // 执行预测
//    QString stage = classifier.predict(sample_input);
//    qDebug() << "预测睡眠阶段:" << stage;

//    return app.exec();
//}
