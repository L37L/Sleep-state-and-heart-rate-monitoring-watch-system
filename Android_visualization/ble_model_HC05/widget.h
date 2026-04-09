#ifndef WIDGET_H
#define WIDGET_H
#pragma execution_character_set("utf-8")

#include <QWidget>
#include <QMessageBox>
#include <QtBluetooth/qtbluetoothglobal.h>
#include <QtBluetooth/qbluetoothlocaldevice.h>
#include <qbluetoothaddress.h>
#include <qbluetoothdevicediscoveryagent.h>
#include <qbluetoothlocaldevice.h>
#include <qbluetoothsocket.h>
#include <QScrollBar>
#include <QBluetoothSocket>
#include <QDebug>

#include <QtCharts/QLineSeries>        //画线曲线头文件
#include <QtCharts/QValueAxis>         //画坐标轴头文件
#include <QtCharts/QChartView>         //画绘图区域头文件
#include <QtCore/QTimer>               //时间定时器头文件
#include <QtWidgets/QGesture>          //手势头文件（鼠标动作）
#include <QtWidgets/QGraphicsScene>    //绘图屏幕参数头文件
#include <QtWidgets/QGraphicsView>     //绘图区域显示头文件
#include <QtGui/QMouseEvent>           //鼠标动作时间头文件（产生槽函数）

#include "sleep_stage.h"
#include "globalData.h"
#include "qcustomplot.h"
#include "model.h"

using namespace QtCharts;

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    QBluetoothLocalDevice *localDevice;                         //获取本地设备的蓝牙状态信息
    QBluetoothDeviceDiscoveryAgent *deviceDiscoveryAgent;    //搜索周围蓝牙设备
    QBluetoothDeviceInfo deviceInfo;                         //保存需要连接的设备的信息
    QBluetoothSocket *socket;
    //绘图定义变量
    QChartView *chartview_Vs;
    QChart *chart_Vs;
    QLineSeries *m_series_line_Vsua;
    QLineSeries *m_series_line_Vsub;
    QLineSeries *m_series_line_Vsuc;
    QTimer m_timer_1ms;
    QTimer m_timer_50ms;
    // 在类声明中添加成员变量
    QVector<float> fileData;  // 存储文件数据
    int currentFileIndex = 0; // 当前读取的文件数据索引

private slots:
    void on_pushButton_open_pressed();
    void on_pushButton_disconnect_pressed();
    void on_pushButton_reset_pressed();
    void on_pushButton_clean_pressed();
    void on_pushButton_search_pressed();
    void on_pushButton_connect_pressed();
    void on_pushButton_stop_pressed();
    void on_pushButton_run_pressed();
    void on_pushButton_staging_pressed();
    void addBlueToothList(const QBluetoothDeviceInfo &info);
    void bluetoothConnectedEvent();
    void bluetoothDisconnectedEvent();
    void socketError(QBluetoothSocket::SocketError error);
    void readBluetoothDataEvent();
    void dealdata_1ms();
    void dealdata_50ms();
    void onMouseMoveHistory(QMouseEvent* event); // 历史图鼠标事件

private:
    int UartRdCharRxBuff(void);     //将数据转换成char型
    int UartRdWordRxBuff(void);     //数据转换成int型
    sleep_stage *sleep_window = nullptr;  // 声明新窗口指针



    Ui::Widget *ui;
};
#endif // WIDGET_H
