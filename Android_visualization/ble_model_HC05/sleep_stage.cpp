#include "sleep_stage.h"
#include "ui_sleep_stage.h"
#include <QFile>
#include <QTextStream>
#include <QStringList>

sleep_stage::sleep_stage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::sleep_stage)
{
    ui->setupUi(this);
    setWindowTitle("sleep_stage");

    //绘图界面
    ui->plotSleep_stage->addGraph();
    QCPGraph *graph = ui->plotSleep_stage->graph(0); // 获取刚添加的图形对象

    // 设置线型（必须在QCPGraph对象上调用）
    graph->setPen(QPen(QColor(99, 169, 255)));       // 设置颜色和线宽
    graph->setLineStyle(QCPGraph::lsStepLeft);       // 关键修正：在graph对象上调用

    // 1. 创建文本刻度器（用于自定义标签）
    QSharedPointer<QCPAxisTickerText> yTicker(new QCPAxisTickerText);

    // 2. 设置刻度位置和标签
    QVector<double> yTicks = {0, 1, 2, 3};
    QVector<QString> yLabels = {"清醒", "浅睡", "深睡", "REM"};
    for (int i = 0; i < yTicks.size(); ++i) {
        yTicker->addTick(yTicks[i], yLabels[i]); // 添加刻度值和对应标签
    }

    // 3. 应用刻度器到 Y 轴
    ui->plotSleep_stage->yAxis->setTicker(yTicker);

    // 4. 固定 Y 轴范围
    ui->plotSleep_stage->yAxis->setRange(-0.5, 3.5); // 扩展范围以显示完整标签
//    ui->plotSleep_stage->yAxis->setAutoTickStep(false); // 禁用自动间隔计算

    ui->plotSleep_stage->xAxis->setLabel("TIME");
    ui->plotSleep_stage->yAxis->setLabel("Sleep Stage");
    ui->plotSleep_stage->xAxis->setRange(0,1);
    ui->plotSleep_stage->yAxis->setRange(-0.1,3);
    ui->plotSleep_stage->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    connect(ui->plotSleep_stage->xAxis, SIGNAL(rangeChanged(QCPRange)), ui->plotSleep_stage->xAxis, SLOT(setRange(QCPRange)));
    connect(ui->plotSleep_stage->yAxis, SIGNAL(rangeChanged(QCPRange)), ui->plotSleep_stage->yAxis, SLOT(setRange(QCPRange)));

    connect(&m_timer_50ms_2, &QTimer::timeout, this, &sleep_stage::dealstage_50ms);
    m_timer_50ms_2.setTimerType(Qt::PreciseTimer);
    m_timer_50ms_2.setInterval(50);

    stage_num = 0;
    stage = "Checking";
    m_timer_50ms_2.start();
}

sleep_stage::~sleep_stage()
{
    stage_num = 0;
    stage = "Checking";
    m_timer_50ms_2.stop();
    delete ui;  
}

void sleep_stage::dealstage_50ms()
{

    if(gnUartRxRecDoneFlag == 1)
    {
        // 执行预测
        stage = classifier.predict(gvBMPShow);
//        qDebug() << "Predicted sleep_stage:" << stage;
        gnUartRxRecDoneFlag = 0;
    }

    if(stage == "WAKE")
        stage_num = 0;
    if(stage == "LIGHT")
        stage_num = 1;
    if(stage == "REM")
        stage_num = 3;
    if(stage == "DEEP")
        stage_num = 2;


    // 绘制睡眠阶梯图
    if(stage == "WAKE" || stage == "LIGHT" || stage == "REM" || stage == "DEEP")
    {
        static QTime time(QTime::currentTime());
        double key = time.elapsed()/10000.0; // time elapsed since start of demo, in seconds
        static double lastPointKey = 0;
        if (key-lastPointKey > 0.0001) // at most add point every 2 ms
        {
          // add data to lines:
          ui->plotSleep_stage->graph(0)->addData(key, stage_num);
          lastPointKey = key;
        }
        if(key >= 1)
            ui->plotSleep_stage->xAxis->setRange(key, 1, Qt::AlignRight);
        ui->plotSleep_stage->replot();
    }

    // 重置睡眠标签
    QString label_name("睡眠状态：");
    label_name += stage;
    ui->label_sleepStage->setText(label_name);
}

void sleep_stage::on_pushButton_switch_pressed()
{
    if(stage != "STOP")
    {
        stage = "STOP";
        stage_num = 0;
        m_timer_50ms_2.stop();
    }
    else
    {
        stage = "Checking";
        m_timer_50ms_2.start();
    }
}
