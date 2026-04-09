#ifndef SLEEP_STAGE_H
#define SLEEP_STAGE_H

#include <QWidget>
#include <QDebug>

#include <QMessageBox>
#include <QtCharts/QLineSeries>        //画线曲线头文件
#include <QtCharts/QValueAxis>         //画坐标轴头文件
#include <QtCharts/QChartView>         //画绘图区域头文件
#include <QtCore/QTimer>               //时间定时器头文件
#include <QtWidgets/QGesture>          //手势头文件（鼠标动作）
#include <QtWidgets/QGraphicsScene>    //绘图屏幕参数头文件
#include <QtWidgets/QGraphicsView>     //绘图区域显示头文件
#include <QtGui/QMouseEvent>           //鼠标动作时间头文件（产生槽函数）

#include "globalData.h"
#include "qcustomplot.h"
#include "model.h"

using namespace QtCharts;

namespace Ui {
class sleep_stage;
}

class sleep_stage : public QWidget
{
    Q_OBJECT

public:
    explicit sleep_stage(QWidget *parent = nullptr);
    ~sleep_stage();

    QTimer m_timer_50ms_2;

private slots:
    void dealstage_50ms();
    void on_pushButton_switch_pressed();
private:
    Ui::sleep_stage *ui;
};

#endif // SLEEP_STAGE_H
