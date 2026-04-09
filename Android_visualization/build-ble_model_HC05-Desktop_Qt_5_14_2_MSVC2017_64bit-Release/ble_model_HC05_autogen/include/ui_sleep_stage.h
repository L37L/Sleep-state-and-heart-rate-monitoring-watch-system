/********************************************************************************
** Form generated from reading UI file 'sleep_stage.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SLEEP_STAGE_H
#define UI_SLEEP_STAGE_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_sleep_stage
{
public:
    QLabel *label_title;
    QCustomPlot *plotSleep_stage;
    QLabel *label_sleepStage;
    QPushButton *pushButton_switch;
    QTextBrowser *textBrowser_5;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;

    void setupUi(QWidget *sleep_stage)
    {
        if (sleep_stage->objectName().isEmpty())
            sleep_stage->setObjectName(QString::fromUtf8("sleep_stage"));
        sleep_stage->resize(668, 346);
        sleep_stage->setStyleSheet(QString::fromUtf8("background-color: rgb(245, 245, 245);\n"
""));
        label_title = new QLabel(sleep_stage);
        label_title->setObjectName(QString::fromUtf8("label_title"));
        label_title->setGeometry(QRect(20, 10, 114, 26));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(14);
        font.setBold(true);
        font.setWeight(75);
        label_title->setFont(font);
        label_title->setStyleSheet(QString::fromUtf8("color: rgb(99, 169, 255);"));
        plotSleep_stage = new QCustomPlot(sleep_stage);
        plotSleep_stage->setObjectName(QString::fromUtf8("plotSleep_stage"));
        plotSleep_stage->setGeometry(QRect(20, 40, 481, 250));
        plotSleep_stage->setMinimumSize(QSize(350, 250));
        plotSleep_stage->setMaximumSize(QSize(16777215, 200));
        plotSleep_stage->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        label_sleepStage = new QLabel(sleep_stage);
        label_sleepStage->setObjectName(QString::fromUtf8("label_sleepStage"));
        label_sleepStage->setGeometry(QRect(30, 290, 221, 40));
        label_sleepStage->setMinimumSize(QSize(0, 40));
        label_sleepStage->setMaximumSize(QSize(16777215, 40));
        label_sleepStage->setFont(font);
        label_sleepStage->setStyleSheet(QString::fromUtf8("color: rgb(99, 169, 255);"));
        pushButton_switch = new QPushButton(sleep_stage);
        pushButton_switch->setObjectName(QString::fromUtf8("pushButton_switch"));
        pushButton_switch->setGeometry(QRect(530, 270, 120, 20));
        pushButton_switch->setMinimumSize(QSize(120, 0));
        pushButton_switch->setMaximumSize(QSize(120, 16777215));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font1.setPointSize(10);
        font1.setBold(true);
        font1.setWeight(75);
        pushButton_switch->setFont(font1);
        pushButton_switch->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"	border-radius: 5px;\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	background-color: transparent;\n"
"	color: rgb(0, 0, 0);\n"
"	border-radius: 5px;\n"
"}"));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/tubiao/fendudu.png"), QSize(), QIcon::Normal, QIcon::Off);
        icon.addFile(QString::fromUtf8(":/tubiao/fendudu.png"), QSize(), QIcon::Normal, QIcon::On);
        pushButton_switch->setIcon(icon);
        textBrowser_5 = new QTextBrowser(sleep_stage);
        textBrowser_5->setObjectName(QString::fromUtf8("textBrowser_5"));
        textBrowser_5->setGeometry(QRect(10, 20, 501, 311));
        textBrowser_5->setStyleSheet(QString::fromUtf8("background-color: transparent;\n"
"border: 1px solid #ddd;\n"
"border-color: rgb(8, 8, 8);\n"
"border-radius: 10px;\n"
"padding: 4px;"));
        widget = new QWidget(sleep_stage);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(520, 20, 143, 224));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setFont(font1);

        verticalLayout->addWidget(label);

        label_2 = new QLabel(widget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setFont(font1);

        verticalLayout->addWidget(label_2);

        label_3 = new QLabel(widget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setFont(font1);
        label_3->setStyleSheet(QString::fromUtf8("color: rgb(85, 170, 255);"));

        verticalLayout->addWidget(label_3);

        label_4 = new QLabel(widget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setFont(font1);
        label_4->setStyleSheet(QString::fromUtf8("color: rgb(0, 170, 0);"));

        verticalLayout->addWidget(label_4);

        label_5 = new QLabel(widget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setFont(font1);
        label_5->setStyleSheet(QString::fromUtf8("color: rgb(255, 170, 0);"));

        verticalLayout->addWidget(label_5);

        label_6 = new QLabel(widget);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setFont(font1);
        label_6->setStyleSheet(QString::fromUtf8("color: rgb(170, 0, 0);"));

        verticalLayout->addWidget(label_6);

        verticalLayout->setStretch(1, 2);
        verticalLayout->setStretch(2, 2);
        verticalLayout->setStretch(3, 2);
        verticalLayout->setStretch(4, 2);
        verticalLayout->setStretch(5, 2);
        textBrowser_5->raise();
        label_2->raise();
        label_3->raise();
        label_4->raise();
        label_5->raise();
        label_6->raise();
        label_sleepStage->raise();
        pushButton_switch->raise();
        plotSleep_stage->raise();
        label_title->raise();

        retranslateUi(sleep_stage);

        QMetaObject::connectSlotsByName(sleep_stage);
    } // setupUi

    void retranslateUi(QWidget *sleep_stage)
    {
        sleep_stage->setWindowTitle(QCoreApplication::translate("sleep_stage", "Form", nullptr));
        label_title->setText(QCoreApplication::translate("sleep_stage", "\347\235\241\347\234\240\347\212\266\346\200\201\350\256\260\345\275\225", nullptr));
        label_sleepStage->setText(QCoreApplication::translate("sleep_stage", "\347\235\241\347\234\240\347\212\266\346\200\201\357\274\232", nullptr));
        pushButton_switch->setText(QCoreApplication::translate("sleep_stage", "\346\232\202\345\201\234/\347\273\247\347\273\255", nullptr));
        label->setText(QCoreApplication::translate("sleep_stage", "<html><head/><body><p align=\"center\">\347\235\241\347\234\240\345\217\202\350\200\203\345\200\274\357\274\232</p></body></html>", nullptr));
        label_2->setText(QCoreApplication::translate("sleep_stage", "<html><head/><body><p>\347\235\241\347\234\240\346\227\266\351\225\277\357\274\2326-8\345\260\217\346\227\266</p></body></html>", nullptr));
        label_3->setText(QCoreApplication::translate("sleep_stage", "<html><head/><body><p>\346\270\205\351\206\222\346\257\224\344\276\213\357\274\232&lt;10%</p></body></html>", nullptr));
        label_4->setText(QCoreApplication::translate("sleep_stage", "<html><head/><body><p>\346\265\205\347\235\241\346\257\224\344\276\213\357\274\232&lt;50%</p></body></html>", nullptr));
        label_5->setText(QCoreApplication::translate("sleep_stage", "<html><head/><body><p>\346\267\261\347\235\241\346\257\224\344\276\213\357\274\23220-60%</p></body></html>", nullptr));
        label_6->setText(QCoreApplication::translate("sleep_stage", "<html><head/><body><p>\345\277\253\351\200\237\347\234\274\345\212\250\346\257\224\344\276\213\357\274\23210-30%</p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class sleep_stage: public Ui_sleep_stage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SLEEP_STAGE_H
