#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setFixedSize(744, 567);
    //实例化蓝牙相关对象
    deviceDiscoveryAgent = new QBluetoothDeviceDiscoveryAgent();
    localDevice = new QBluetoothLocalDevice();
    socket = new QBluetoothSocket(QBluetoothServiceInfo::RfcommProtocol);

    //设置显示本地蓝牙名称
    QString label_name("本地蓝牙：");
    label_name += localDevice->name();
    ui->label_blename->setText(label_name);

    //关联发现设备的槽函数，当扫描发现周围的蓝牙设备时，会发出deviceDiscovered信号
    connect(deviceDiscoveryAgent, SIGNAL(deviceDiscovered(QBluetoothDeviceInfo)),this,SLOT(addBlueToothList(QBluetoothDeviceInfo)));
    connect(socket, &QBluetoothSocket::readyRead, this, &Widget::readBluetoothDataEvent);

    //自动打开蓝牙
    if(localDevice ->hostMode() == QBluetoothLocalDevice::HostPoweredOff)
    {
        localDevice->powerOn();
    }

    //初始化定时器
    m_timer_1ms.setTimerType(Qt::PreciseTimer);
    m_timer_1ms.setInterval(1);

    connect(&m_timer_1ms, &QTimer::timeout, this, &Widget::dealdata_1ms);

    //绘图界面
    ui->plotHeart->addGraph();
    ui->plotHeart->graph(0)->setPen(QPen(QColor(40, 110, 255)));
    ui->plotHeart->xAxis->setLabel("采样点");
    ui->plotHeart->yAxis->setLabel("心电信号");
    ui->plotHeart->xAxis->setRange(0,1);
    ui->plotHeart->yAxis->setRange(200,1000);
    ui->plotHeart->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
    ui->plotHeart->graph(0)->setSmooth(true);
    QPen pen;
    pen.setColor(Qt::red);
    pen.setWidth(1);
    ui->plotHeart->graph(0)->setPen(pen);

    connect(ui->plotHeart->xAxis, SIGNAL(rangeChanged(QCPRange)), ui->plotHeart->xAxis, SLOT(setRange(QCPRange)));
    connect(ui->plotHeart->yAxis, SIGNAL(rangeChanged(QCPRange)), ui->plotHeart->yAxis, SLOT(setRange(QCPRange)));

    connect(&m_timer_50ms, &QTimer::timeout, this, &Widget::dealdata_50ms);
    m_timer_50ms.setTimerType(Qt::PreciseTimer);
    m_timer_50ms.setInterval(70);

    gvBMP.resize(60);
    gvSignal.resize(60);
    gvBMPShow.resize(60);
    gvSignalShow.resize(60);
    stop_flag = 0 ;

    ui->plotHeart_history->addGraph();
    ui->plotHeart_history->graph(0)->setPen(QPen(QColor(40, 110, 255)));
    ui->plotHeart_history->xAxis->setLabel("采样点");
    ui->plotHeart_history->yAxis->setLabel("心率");
    ui->plotHeart_history->xAxis->setRange(0,60);
    ui->plotHeart_history->yAxis->setRange(0,120);
    ui->plotHeart_history->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
    ui->plotHeart_history->graph(0)->setSmooth(true);
    QPen pen2;
    pen.setColor(Qt::blue);
    pen.setWidth(3);
    ui->plotHeart_history->graph(0)->setPen(pen2);

    connect(ui->plotHeart_history->xAxis, SIGNAL(rangeChanged(QCPRange)), ui->plotHeart_history->xAxis, SLOT(setRange(QCPRange)));
    connect(ui->plotHeart_history->yAxis, SIGNAL(rangeChanged(QCPRange)), ui->plotHeart_history->yAxis, SLOT(setRange(QCPRange)));

    //指示灯
    ui->RunLed->setStyleSheet("QPushButton{border-style:solid;"
                              "            border-width:1px;"
                              "            border-color:black;"
                              "            border-radius:5px;"
                              "            background-color:red}");

    ui->pushButton_run->setEnabled(false);
    ui->pushButton_stop->setEnabled(false);

    ui->plotHeart_history->setMouseTracking(true);
    ui->plotHeart_history->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    // 连接历史心率图鼠标事件
    connect(ui->plotHeart_history, &QCustomPlot::mouseMove, this, &Widget::onMouseMoveHistory);

//    // 读取文件数据
//    QFile file("D:/Desktop/undergraduate_design/BlueTooth_software/ble_model/模拟数据.txt");
//    if (file.open(QIODevice::ReadOnly)) {
//        QTextStream in(&file);
//        QString content = in.readAll();
//        QStringList values = content.split(',');
//        for (const QString &val : values) {
//            bool ok;
//            float num = val.toFloat(&ok);
//            if (ok) {
//                fileData.append(num);
//            }
//        }
//        file.close();
//    }
//    if (!file.open(QIODevice::ReadOnly))
//        qDebug() << "文件打开失败，错误信息：" << file.errorString();
//    currentFileIndex = 0; // 初始化索引
}

Widget::~Widget()
{
    delete ui;
}


//手动打开蓝牙
void Widget::on_pushButton_open_pressed()
{
    localDevice->powerOn();
}

//搜索蓝牙设备
void Widget::on_pushButton_search_pressed()
{
    ui->comboBox_name->clear();
    deviceDiscoveryAgent->start();
    QMessageBox::information(this,"提示","正在搜索中...");
}
//当搜索到周围的设备时会调用当前的槽函数
void Widget::addBlueToothList(const QBluetoothDeviceInfo &info)
{
    QString label= QString("%1 %2").arg(info.address().toString()).arg(info.name());
    ui->comboBox_name->addItem(label); //添加字符串到comboBox上
}

//断开蓝牙设备
void Widget::on_pushButton_disconnect_pressed()
{
    QMessageBox::StandardButton result = QMessageBox::information(this,"连接提示","是否断开蓝牙？",QMessageBox::Yes|QMessageBox::No);
    if(result == QMessageBox::Yes)
    {
        if(socket)
        {
            socket->disconnectFromService();
        }
    }
}

//清除数据
void Widget::on_pushButton_clean_pressed()
{
//    ui->textEdit_receive->clear();
    ui->plotHeart->graph(0)->data().data()->clear();
}

/*默认指定的UUID服务*/
static const QLatin1String serviceUuid("00001101-0000-1000-8000-00805F9B34FB");
//连接蓝牙
void Widget::on_pushButton_connect_pressed()
{
    QString text = ui->comboBox_name->currentText();
    int index = text.indexOf(' ');
    if(index == -1) return;
    QBluetoothAddress address(text.left(index));
    QString connect_device="是否开始连接蓝牙设备:\n";
    connect_device+=ui->comboBox_name->currentText();
    QMessageBox::StandardButton result2 = QMessageBox::information(this,tr("连接提示"),connect_device,QMessageBox::Yes|QMessageBox::No);
    /*低功耗蓝牙设备*/
    if(result2 == QMessageBox::Yes)
    {
        if(socket->state() == QBluetoothSocket::ConnectedState)
        {
            socket->disconnectFromService();
        }
        socket->connectToService(address, QBluetoothUuid(serviceUuid) ,QIODevice::ReadWrite);

        connect(socket, SIGNAL(connected()), this, SLOT(bluetoothConnectedEvent()));
        connect(socket, SIGNAL(disconnected()),this, SLOT(bluetoothDisconnectedEvent()));
        connect(socket, SIGNAL(error(QBluetoothSocket::SocketError)), this, SLOT(socketError(QBluetoothSocket::SocketError)));
    }
}

// 蓝牙连接操作——打开所有定时器
void Widget::bluetoothConnectedEvent()
{
    deviceDiscoveryAgent->stop();
//    qDebug() << "The android device has been connected successfully!";

    QMessageBox::information(this,tr("Info"),tr("successful connection!"));
    m_timer_1ms.start();
    m_timer_50ms.start();
    ui->pushButton_stop->setEnabled(true);
}

// 断开蓝牙——关闭所有定时器
void Widget::bluetoothDisconnectedEvent()
{
//    qDebug() << "The android device has been disconnected successfully!";
    QMessageBox::information(this,tr("Info"),tr("successful disconnection!"));
    m_timer_1ms.stop();
    m_timer_50ms.stop();
}

// 蓝牙连接错误报告
void Widget::socketError(QBluetoothSocket::SocketError error)
{
    // 获取错误码并处理
    switch (error) {
    case QBluetoothSocket::NoSocketError:
        QMessageBox::critical(this, "提示", "没有发生错误！");
//        qDebug() << "No error.";
        break;
    case QBluetoothSocket::ServiceNotFoundError:
//        qDebug() << "Service not found.";
        QMessageBox::critical(this, "警告", "没有找到服务！");
        break;
    case QBluetoothSocket::NetworkError:
//        qDebug() << "Network error.";
        QMessageBox::critical(this, "警告", "网络错误！");
        break;
    default:
//        qDebug() << "Unknown error code:" << error;
        QMessageBox::critical(this, "警告", "未知错误！");
        break;
    }
}


//读取数据
void Widget::readBluetoothDataEvent()
{

/* 读取数据到环形存储区*/
    int nRxAllLength;
    QByteArray recvData;
    recvData.resize(256);
    uint8_t gnReceiveData[256];
    nRxAllLength = socket->bytesAvailable();
//    qDebug() << "nRxAllLength = " << nRxAllLength;
    recvData = socket->readAll();

    if(stop_flag == 0)
    {
        for(int i=0; i<nRxAllLength; i++)
        {
            gnReceiveData[i] = recvData[i];
        }
    }

//    QScrollBar * scrollbar = ui->textEdit_receive->verticalScrollBar();
//    if(scrollbar)
//    {
//        scrollbar -> setSliderPosition(scrollbar ->maximum());
//    }
    for(int i=0; i<nRxAllLength; i++)
    {
        nUartRxBuffer[nUartRxBufHead] = gnReceiveData[i];
        nUartRxBufHead++;
        if(nUartRxBufHead>=UART_RX_BUF_SIZE)	nUartRxBufHead=0;
        if(nUartRxBufHead==nUartRxBufTail)
        {
            nUartRxBufTail++;
            if(nUartRxBufTail>=UART_RX_BUF_SIZE)	nUartRxBufTail=0;
        }
    }
}

// 读取ECG信号处理为整数
void Widget::dealdata_1ms()
{
    nUartRxLengthTemp = nUartRxBufHead - nUartRxBufTail;
    if(nUartRxLengthTemp < 0)
        nUartRxLengthTemp += UART_RX_BUF_SIZE;

    if(nUartRxLengthTemp >= 7)
    {
        for (int i=0;i<8;i++)
        {
           gnUartRxDataBuffer[i] = UartRdCharRxBuff();
        }
        gnUTCms++;
        if(gnUartRxDataBuffer[0] == 3 && gnUartRxDataBuffer[6] == 2)
        {
            gnSignal = (gnUartRxDataBuffer[2]) | gnUartRxDataBuffer[1]<<8;
            QS_flag = gnUartRxDataBuffer[3];
            gnBMP = (gnUartRxDataBuffer[5]) | gnUartRxDataBuffer[4]<<8;
        }
        if(gnSignal > 1024)
            gnSignal = 1024;
    }

//    模拟信号读取
//    if (currentFileIndex < fileData.size())
//    {
//        gnBMP = static_cast<int>(fileData[currentFileIndex]); // 转换为整数（假设原数据为整型）
//        currentFileIndex++;
//    }
//    if(currentFileIndex >= fileData.size())
//        qDebug() << "Done";

    store_cnt++;
    if(store_cnt == 500)
    {
        gvBMP[gnLatchCnt] = gnBMP;
        gvSignal[gnLatchCnt] = gnSignal;

        gnLatchCnt++;
        store_cnt = 0;
    }

    if(gnLatchCnt == 59)     //每8个点存储一次
    {
        for(int i = 0; i < 60; i++)
        {
            gvBMPShow[i] = gvBMP[i];
            gvSignalShow[i] = gvSignal[i];
        }
        gnUartRxRecDoneFlag = 1;
        gnLatchCnt = 0;
    }
//    qDebug() << gnUartRxRecDoneFlag;
    // 控制运行灯闪烁
    gnRunLedCnt++;
    if(gnRunLedCnt>100)
    {
        gnRunLedCnt = 0;
    }
    if(gnRunLedCnt > 50)
    {
        ui->RunLed->setStyleSheet("QPushButton{border-style:solid;"
                                  "            border-width:1px;"
                                  "            border-color:black;"
                                  "            border-radius:5px;"
                                  "            background-color:green}");
    }
    else
    {
        ui->RunLed->setStyleSheet("QPushButton{border-style:solid;"
                                  "            border-width:1px;"
                                  "            border-color:black;"
                                  "            border-radius:5px;"
                                  "            background-color:purple}");
    }
}

// ECG信号绘图
void Widget::dealdata_50ms()
{
    static QTime time(QTime::currentTime());
    double key = time.elapsed()/10000.0; // time elapsed since start of demo, in seconds
    static double lastPointKey = 0;
    if (key-lastPointKey > 0.0001) // at most add point every 2 ms
    {
      // add data to lines:
      ui->plotHeart->graph(0)->addData(key, gnSignal);
      lastPointKey = key;
    }
    if(key >= 1)
        ui->plotHeart->xAxis->setRange(key, 1, Qt::AlignRight);
    ui->plotHeart->replot();

    draw_cnt++;
    if(draw_cnt == 20)//1714
    {
        QString label_name("心率：   ");
        QString label_non("non");


        if(QS_flag == 1)
        {
            static QTime time(QTime::currentTime());
            double key = time.elapsed()/7500.0; // time elapsed since start of demo, in seconds
            static double lastPointKey = 0;
            if (key-lastPointKey > 0.001) // at most add point every 2 ms
            {
              // add data to lines:
              ui->plotHeart_history->graph(0)->addData(key, gnBMP);
              lastPointKey = key;
            }
            if(key >= 60)
                ui->plotHeart_history->xAxis->setRange(key, 60, Qt::AlignRight);
            ui->plotHeart_history->replot();

            label_name += QString::number(gnBMP);
        }
        else
            label_name += label_non;
        ui->label_BMP->setText(label_name);

        draw_cnt = 0;
    }
    if(stop_flag == 0)
        ui->pushButton_run->setEnabled(false);
}

//重新设置
void Widget::on_pushButton_reset_pressed()
{
    ui->plotHeart->yAxis->setRange(200, 1000);
    ui->plotHeart->replot();
    ui->plotHeart_history->yAxis->setRange(0,120);
    ui->plotHeart_history->replot();
}

void Widget::on_pushButton_stop_pressed()
{
    stop_flag = 1;
    if(stop_flag == 1)
    {
        m_timer_1ms.stop();
        m_timer_50ms.stop();
        ui->RunLed->setStyleSheet("QPushButton{border-style:solid;"
                                  "            border-width:1px;"
                                  "            border-color:black;"
                                  "            border-radius:5px;"
                                  "            background-color:red}");
    }
    ui->pushButton_run->setEnabled(true);
}

// 重新打开定时器
void Widget::on_pushButton_run_pressed()
{
    stop_flag = 0;
    m_timer_1ms.start();
    m_timer_50ms.start();

}

// 睡眠分析
void Widget::on_pushButton_staging_pressed()
{
    if (!sleep_window) {
        sleep_window = new sleep_stage();
    }
    sleep_window->show();
}

int Widget::UartRdCharRxBuff()
{
    int iTemp;
    iTemp = nUartRxBuffer[nUartRxBufTail];
    if( nUartRxBufHead == nUartRxBufTail )
    {
        nUartRxBufTail++;
        if( nUartRxBufTail>=UART_RX_BUF_SIZE ) nUartRxBufTail=0;
        nUartRxBufHead = nUartRxBufTail;
    }
    else
    {
        nUartRxBufTail++;
        if( nUartRxBufTail>=UART_RX_BUF_SIZE ) nUartRxBufTail=0;
    }
    return iTemp;
}

int Widget::UartRdWordRxBuff()
{
    int iTemp;
    iTemp = UartRdCharRxBuff()<<8;
    iTemp = UartRdCharRxBuff();
    return iTemp;
}

void Widget::onMouseMoveHistory(QMouseEvent* event)
{
    double x = ui->plotHeart_history->xAxis->pixelToCoord(event->pos().x());
    double y = ui->plotHeart_history->yAxis->pixelToCoord(event->pos().y());

    // 查找最近数据点（时间轴为秒）
    QCPGraphDataContainer::const_iterator it = ui->plotHeart_history->graph(0)->data()->findBegin(x);
    if (it != ui->plotHeart_history->graph(0)->data()->constEnd())
    {
        // 转换为分钟显示
        int minutes = static_cast<int>(x / 60);
        int seconds = static_cast<int>(x) % 60;

        QToolTip::showText(
            event->globalPos(),
            QString("Time: %1:%2\nBPM: %3").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0')).arg(it->value),
            ui->plotHeart_history
        );
    }
}
