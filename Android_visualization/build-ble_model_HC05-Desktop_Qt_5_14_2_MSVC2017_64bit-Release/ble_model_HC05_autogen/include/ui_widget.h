/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>
#include <qcustomplot.h>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QLabel *label;
    QLabel *label_2;
    QFrame *line;
    QTextBrowser *textBrowser_3;
    QTextBrowser *textBrowser_4;
    QTextBrowser *textBrowser_5;
    QCustomPlot *plotHeart_history;
    QPushButton *pushButton_staging;
    QCustomPlot *plotHeart;
    QPushButton *pushButton_reset;
    QPushButton *pushButton_stop;
    QPushButton *pushButton_run;
    QPushButton *pushButton_clean;
    QComboBox *comboBox_name;
    QLabel *label_blename;
    QFrame *line_2;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *label_3;
    QLabel *label_BMP;
    QFrame *line_3;
    QPushButton *pushButton_connect;
    QPushButton *pushButton_search;
    QPushButton *pushButton_open;
    QPushButton *pushButton_disconnect;
    QPushButton *RunLed;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName(QString::fromUtf8("Widget"));
        Widget->resize(744, 567);
        Widget->setStyleSheet(QString::fromUtf8("background-color: rgb(245, 245, 245);\n"
""));
        label = new QLabel(Widget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(230, 397, 71, 21));
        label->setMaximumSize(QSize(200, 16777215));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font.setPointSize(12);
        font.setBold(false);
        font.setWeight(50);
        label->setFont(font);
        label_2 = new QLabel(Widget);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(230, 50, 71, 28));
        label_2->setMaximumSize(QSize(200, 16777215));
        label_2->setFont(font);
        line = new QFrame(Widget);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(10, 40, 681, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        textBrowser_3 = new QTextBrowser(Widget);
        textBrowser_3->setObjectName(QString::fromUtf8("textBrowser_3"));
        textBrowser_3->setGeometry(QRect(210, 400, 521, 151));
        textBrowser_3->setStyleSheet(QString::fromUtf8("background-color: transparent;\n"
"border: 1px solid #ddd;\n"
"border-color: rgb(8, 8, 8);\n"
"border-radius: 10px;\n"
"padding: 4px;"));
        textBrowser_4 = new QTextBrowser(Widget);
        textBrowser_4->setObjectName(QString::fromUtf8("textBrowser_4"));
        textBrowser_4->setGeometry(QRect(10, 60, 191, 491));
        textBrowser_4->setStyleSheet(QString::fromUtf8("background-color: transparent;\n"
"border: 1px solid #ddd;\n"
"border-color: rgb(8, 8, 8);\n"
"border-radius: 10px;\n"
"padding: 4px;"));
        textBrowser_5 = new QTextBrowser(Widget);
        textBrowser_5->setObjectName(QString::fromUtf8("textBrowser_5"));
        textBrowser_5->setGeometry(QRect(210, 60, 521, 331));
        textBrowser_5->setStyleSheet(QString::fromUtf8("background-color: transparent;\n"
"border: 1px solid #ddd;\n"
"border-color: rgb(8, 8, 8);\n"
"border-radius: 10px;\n"
"padding: 4px;"));
        plotHeart_history = new QCustomPlot(Widget);
        plotHeart_history->setObjectName(QString::fromUtf8("plotHeart_history"));
        plotHeart_history->setGeometry(QRect(220, 420, 500, 120));
        plotHeart_history->setMinimumSize(QSize(500, 120));
        plotHeart_history->setMaximumSize(QSize(16777215, 120));
        plotHeart_history->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);\n"
""));
        pushButton_staging = new QPushButton(Widget);
        pushButton_staging->setObjectName(QString::fromUtf8("pushButton_staging"));
        pushButton_staging->setGeometry(QRect(20, 250, 131, 25));
        pushButton_staging->setMinimumSize(QSize(60, 25));
        pushButton_staging->setMaximumSize(QSize(200, 25));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font1.setPointSize(10);
        font1.setBold(true);
        font1.setWeight(75);
        pushButton_staging->setFont(font1);
        pushButton_staging->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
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
"}\n"
""));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/tubiao/shuijiao_1.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_staging->setIcon(icon);
        pushButton_staging->setIconSize(QSize(16, 16));
        plotHeart = new QCustomPlot(Widget);
        plotHeart->setObjectName(QString::fromUtf8("plotHeart"));
        plotHeart->setGeometry(QRect(220, 80, 500, 300));
        plotHeart->setMinimumSize(QSize(500, 300));
        plotHeart->setMaximumSize(QSize(16777215, 300));
        plotHeart->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);\n"
""));
        pushButton_reset = new QPushButton(Widget);
        pushButton_reset->setObjectName(QString::fromUtf8("pushButton_reset"));
        pushButton_reset->setGeometry(QRect(20, 130, 120, 20));
        pushButton_reset->setMinimumSize(QSize(120, 20));
        pushButton_reset->setMaximumSize(QSize(120, 20));
        QFont font2;
        font2.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font2.setPointSize(10);
        font2.setBold(true);
        font2.setWeight(75);
        pushButton_reset->setFont(font2);
        pushButton_reset->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	background-color: transparent;\n"
"	color: rgb(0, 0, 0);\n"
"	border-radius: 5px;\n"
"}"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/tubiao/pikaqiu_1.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_reset->setIcon(icon1);
        pushButton_reset->setIconSize(QSize(16, 16));
        pushButton_stop = new QPushButton(Widget);
        pushButton_stop->setObjectName(QString::fromUtf8("pushButton_stop"));
        pushButton_stop->setGeometry(QRect(20, 160, 120, 20));
        pushButton_stop->setMinimumSize(QSize(120, 20));
        pushButton_stop->setMaximumSize(QSize(120, 20));
        pushButton_stop->setFont(font1);
        pushButton_stop->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	background-color: transparent;\n"
"	color: rgb(0, 0, 0);\n"
"	border-radius: 5px;\n"
"}"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/tubiao/jienigui_1.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_stop->setIcon(icon2);
        pushButton_stop->setIconSize(QSize(16, 16));
        pushButton_run = new QPushButton(Widget);
        pushButton_run->setObjectName(QString::fromUtf8("pushButton_run"));
        pushButton_run->setGeometry(QRect(20, 190, 120, 20));
        pushButton_run->setMinimumSize(QSize(120, 20));
        pushButton_run->setMaximumSize(QSize(120, 20));
        pushButton_run->setFont(font1);
        pushButton_run->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	background-color: transparent;\n"
"	color: rgb(0, 0, 0);\n"
"	border-radius: 5px;\n"
"}"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/tubiao/zhongzi_1.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_run->setIcon(icon3);
        pushButton_run->setIconSize(QSize(16, 16));
        pushButton_clean = new QPushButton(Widget);
        pushButton_clean->setObjectName(QString::fromUtf8("pushButton_clean"));
        pushButton_clean->setGeometry(QRect(20, 220, 120, 20));
        pushButton_clean->setMinimumSize(QSize(120, 20));
        pushButton_clean->setMaximumSize(QSize(60, 20));
        QFont font3;
        font3.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font3.setPointSize(10);
        font3.setBold(true);
        font3.setWeight(75);
        font3.setStyleStrategy(QFont::PreferAntialias);
        pushButton_clean->setFont(font3);
        pushButton_clean->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	background-color: transparent;\n"
"	color: rgb(0, 0, 0);\n"
"	border-radius: 5px;\n"
"}"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/tubiao/gaga_1.png"), QSize(), QIcon::Normal, QIcon::Off);
        pushButton_clean->setIcon(icon4);
        pushButton_clean->setIconSize(QSize(16, 16));
        comboBox_name = new QComboBox(Widget);
        comboBox_name->setObjectName(QString::fromUtf8("comboBox_name"));
        comboBox_name->setGeometry(QRect(21, 92, 170, 22));
        comboBox_name->setMinimumSize(QSize(170, 0));
        comboBox_name->setMaximumSize(QSize(170, 16777215));
        label_blename = new QLabel(Widget);
        label_blename->setObjectName(QString::fromUtf8("label_blename"));
        label_blename->setGeometry(QRect(21, 71, 165, 16));
        label_blename->setMaximumSize(QSize(170, 16777215));
        QFont font4;
        font4.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font4.setPointSize(8);
        font4.setBold(false);
        font4.setWeight(50);
        label_blename->setFont(font4);
        line_2 = new QFrame(Widget);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(20, 280, 171, 16));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        layoutWidget = new QWidget(Widget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(40, 310, 128, 24));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setMinimumSize(QSize(20, 20));
        label_3->setMaximumSize(QSize(20, 20));
        label_3->setPixmap(QPixmap(QString::fromUtf8(":/tubiao/logo.png")));
        label_3->setScaledContents(true);

        horizontalLayout->addWidget(label_3);

        label_BMP = new QLabel(layoutWidget);
        label_BMP->setObjectName(QString::fromUtf8("label_BMP"));
        label_BMP->setMinimumSize(QSize(100, 0));
        QFont font5;
        font5.setFamily(QString::fromUtf8("\345\276\256\350\275\257\351\233\205\351\273\221"));
        font5.setPointSize(12);
        label_BMP->setFont(font5);
        label_BMP->setStyleSheet(QString::fromUtf8("color: rgb(0, 170, 0);\n"
"color: rgb(170, 0, 0);\n"
""));

        horizontalLayout->addWidget(label_BMP);

        label_BMP->raise();
        label_3->raise();
        line_3 = new QFrame(Widget);
        line_3->setObjectName(QString::fromUtf8("line_3"));
        line_3->setGeometry(QRect(20, 530, 171, 16));
        line_3->setFrameShape(QFrame::HLine);
        line_3->setFrameShadow(QFrame::Sunken);
        pushButton_connect = new QPushButton(Widget);
        pushButton_connect->setObjectName(QString::fromUtf8("pushButton_connect"));
        pushButton_connect->setGeometry(QRect(12, 14, 60, 20));
        pushButton_connect->setMinimumSize(QSize(60, 20));
        pushButton_connect->setMaximumSize(QSize(60, 20));
        pushButton_connect->setFont(font1);
        pushButton_connect->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"	border-radius: 5px;\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	\n"
"	border-radius: 5px;\n"
"	color: rgb(0, 0, 0);\n"
"	background-color: rgb(190, 190, 190);\n"
"}\n"
""));
        pushButton_search = new QPushButton(Widget);
        pushButton_search->setObjectName(QString::fromUtf8("pushButton_search"));
        pushButton_search->setGeometry(QRect(97, 14, 60, 20));
        pushButton_search->setMinimumSize(QSize(60, 20));
        pushButton_search->setMaximumSize(QSize(60, 20));
        pushButton_search->setFont(font1);
        pushButton_search->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"	border-radius: 5px;\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	\n"
"	border-radius: 5px;\n"
"	color: rgb(0, 0, 0);\n"
"	background-color: rgb(190, 190, 190);\n"
"}"));
        pushButton_open = new QPushButton(Widget);
        pushButton_open->setObjectName(QString::fromUtf8("pushButton_open"));
        pushButton_open->setGeometry(QRect(267, 14, 60, 20));
        pushButton_open->setMinimumSize(QSize(60, 20));
        pushButton_open->setMaximumSize(QSize(60, 20));
        pushButton_open->setFont(font1);
        pushButton_open->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"	border-radius: 5px;\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	\n"
"	border-radius: 5px;\n"
"	color: rgb(0, 0, 0);\n"
"	background-color: rgb(190, 190, 190);\n"
"}"));
        pushButton_disconnect = new QPushButton(Widget);
        pushButton_disconnect->setObjectName(QString::fromUtf8("pushButton_disconnect"));
        pushButton_disconnect->setGeometry(QRect(182, 14, 60, 20));
        pushButton_disconnect->setMinimumSize(QSize(60, 20));
        pushButton_disconnect->setMaximumSize(QSize(60, 20));
        pushButton_disconnect->setFont(font1);
        pushButton_disconnect->setStyleSheet(QString::fromUtf8("QPushButton:pressed\n"
"{\n"
"	background-color: rgb(215, 218, 216);\n"
"	border-radius: 5px;\n"
"}\n"
"\n"
"QPushButton\n"
"{\n"
"	\n"
"	border-radius: 5px;\n"
"	color: rgb(0, 0, 0);\n"
"	background-color: rgb(190, 190, 190);\n"
"}"));
        RunLed = new QPushButton(Widget);
        RunLed->setObjectName(QString::fromUtf8("RunLed"));
        RunLed->setGeometry(QRect(352, 17, 15, 15));
        RunLed->setMinimumSize(QSize(15, 15));
        RunLed->setMaximumSize(QSize(15, 15));
        textBrowser_4->raise();
        layoutWidget->raise();
        textBrowser_5->raise();
        line->raise();
        textBrowser_3->raise();
        plotHeart_history->raise();
        label->raise();
        label_2->raise();
        plotHeart->raise();
        line_2->raise();
        pushButton_staging->raise();
        pushButton_clean->raise();
        pushButton_run->raise();
        pushButton_stop->raise();
        pushButton_reset->raise();
        comboBox_name->raise();
        label_blename->raise();
        layoutWidget->raise();
        line_3->raise();

        retranslateUi(Widget);

        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "Widget", nullptr));
        label->setText(QCoreApplication::translate("Widget", "\345\216\206\345\217\262\345\277\203\347\216\207", nullptr));
        label_2->setText(QCoreApplication::translate("Widget", "\345\212\250\346\200\201\346\263\242\345\275\242", nullptr));
        pushButton_staging->setText(QCoreApplication::translate("Widget", "  \347\235\241\347\234\240\345\210\206\346\236\220", nullptr));
        pushButton_reset->setText(QCoreApplication::translate("Widget", "  Auto", nullptr));
        pushButton_stop->setText(QCoreApplication::translate("Widget", "   \346\232\202\345\201\234", nullptr));
        pushButton_run->setText(QCoreApplication::translate("Widget", "   \350\257\273\345\217\226", nullptr));
        pushButton_clean->setText(QCoreApplication::translate("Widget", "   \346\270\205\351\231\244", nullptr));
        label_blename->setText(QCoreApplication::translate("Widget", "\346\220\234\347\264\242\345\210\260\347\232\204\350\223\235\347\211\231\350\256\276\345\244\207\357\274\232\346\234\254\345\234\260\350\223\235\347\211\231\345\220\215\347\247\260", nullptr));
        label_3->setText(QString());
        label_BMP->setText(QCoreApplication::translate("Widget", "\345\277\203\347\216\207", nullptr));
        pushButton_connect->setText(QCoreApplication::translate("Widget", "\350\277\236\346\216\245", nullptr));
        pushButton_search->setText(QCoreApplication::translate("Widget", "\346\220\234\347\264\242", nullptr));
        pushButton_open->setText(QCoreApplication::translate("Widget", "\346\211\223\345\274\200", nullptr));
        pushButton_disconnect->setText(QCoreApplication::translate("Widget", "\346\226\255\345\274\200", nullptr));
        RunLed->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
