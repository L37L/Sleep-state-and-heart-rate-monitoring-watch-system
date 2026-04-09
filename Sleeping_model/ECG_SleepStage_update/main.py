from train import *
from evaluate import *

from torchvision.models import AlexNet
import netron

if __name__ == "__main__":
    all_records = ['mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp01a',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp01b',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp02a',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp02b',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp03',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp04',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp14',#
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp16',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp32',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp37',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp41',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp45',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp48',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp59',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp60',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp61',
                   'mit-bih-polysomnographic-database-1.0.0/mit-bih-polysomnographic-database-1.0.0/slp66'
                   ]
    data_paths_haa = [ #'haaglanden-medisch-centrum-sleep-staging-database-1.1/SN006.edf'
                       #'haaglanden-medisch-centrum-sleep-staging-database-1.1/SN018.edf'
                        ]

    label_paths_haa = [ #'haaglanden-medisch-centrum-sleep-staging-database-1.1/SN006_sleepscoring.edf'
                        #'haaglanden-medisch-centrum-sleep-staging-database-1.1/SN018_sleepscoring.edf'
                       ]

    data_paths_val = 'haaglanden-medisch-centrum-sleep-staging-database-1.1/SN006.edf'

    label_paths_val = 'haaglanden-medisch-centrum-sleep-staging-database-1.1/SN006_sleepscoring.edf'

    # 查看模型结构
    # model = EnhancedSleepModel()
    # input = torch.ones((1, 1, 60))
    # torch.onnx.export(model, input, f='EnhancedSleepModel.onnx')  # 导出 .onnx 文件
    # netron.start('EnhancedSleepModel.onnx')  # 展示结构图

    # for record in all_records:
    #     # 加载数据
    #     sleep_data = load_sleep_data_MIT(record)
    #     # 绘制图形
    #     plot_sleep_data(sleep_data, total_hours=2)
    batch_size = 16
    #
    # # 模型训练
    train_dataset, val_dataset= split_dataset(all_records, data_paths_haa, label_paths_haa)
    k_fold_train(train_dataset, k=10, batch_size=batch_size, epochs=200)

    # 模型验证
    evaluate_model(val_dataset, batch_size=batch_size)
    # device = torch.device('cuda' if torch.cuda.is_available() else 'cpu')
    # model = EnhancedSleepModel().to(device)
    # model.load_state_dict(torch.load("best_model.pth"))
    #
    # dataset = SleepDataset([])
    # data = process_record_HAA(data_paths_val, label_paths_val)
    # X = data['segments']
    # y = data['label']
    # dataset.segments = torch.FloatTensor(np.array(X).reshape(-1, 1, 60))
    # dataset.labels = torch.LongTensor(np.array(y))
    # data_loader = DataLoader(dataset, batch_size=batch_size)
    # evaluate_model(dataset, batch_size=batch_size)

    # # 模型导出
    # my_model = EnhancedSleepModel(input_size=60, num_classes=4)
    # export_model(my_model)

    # 执行搜索
    # best_params, best_model = hyperparam_search(
    #     train_loader,
    #     test_loader,
    #     param_grid,
    #     num_epochs=30,
    # )
    # print(best_params)