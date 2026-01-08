/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QFrame *frame;
    QPushButton *pushButton_chooseFile2;
    QPushButton *pushButton_chooseFile1;
    QPushButton *pushButton_reset;
    QPushButton *pushButton_generate;
    QPushButton *pushButton_viewReport;
    QLabel *label;
    QPushButton *pushButton_viewHistory;
    QPushButton *pushButton_exit;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1225, 725);
        MainWindow->setMinimumSize(QSize(1225, 600));
        MainWindow->setStyleSheet(QString::fromUtf8("background-color: #1E2235;\n"
"color: #fff;"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        frame = new QFrame(centralwidget);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(470, 100, 591, 601));
        frame->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color:   #2A2E45;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    padding: 10px;  \n"
"}\n"
""));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        pushButton_chooseFile2 = new QPushButton(frame);
        pushButton_chooseFile2->setObjectName("pushButton_chooseFile2");
        pushButton_chooseFile2->setGeometry(QRect(330, 120, 201, 51));
        pushButton_chooseFile2->setStyleSheet(QString::fromUtf8("/* Normal State for ALL buttons */\n"
"QPushButton {\n"
"    background-color: #3E3E42;    /* Dark Grey */\n"
"    color: white;\n"
"    border: 1px solid #555555;\n"
"    border-radius: 5px;\n"
"    padding: 10px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"/* Hover Effect (Jab mouse upar aaye) */\n"
"QPushButton:hover {\n"
"    background-color: #505050;    /* Thoda Light Grey */\n"
"    border: 1px solid #777777;\n"
"}\n"
"\n"
"/* Pressed Effect (Jab click karein) */\n"
"QPushButton:pressed {\n"
"    background-color: #2D2D30;\n"
"}"));
        pushButton_chooseFile1 = new QPushButton(frame);
        pushButton_chooseFile1->setObjectName("pushButton_chooseFile1");
        pushButton_chooseFile1->setGeometry(QRect(60, 120, 201, 51));
        pushButton_chooseFile1->setStyleSheet(QString::fromUtf8("/* Normal State for ALL buttons */\n"
"QPushButton {\n"
"    background-color: #3E3E42;    /* Dark Grey */\n"
"    color: white;\n"
"    border: 1px solid #555555;\n"
"    border-radius: 5px;\n"
"    padding: 10px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"/* Hover Effect (Jab mouse upar aaye) */\n"
"QPushButton:hover {\n"
"    background-color: #505050;    /* Thoda Light Grey */\n"
"    border: 1px solid #777777;\n"
"}\n"
"\n"
"/* Pressed Effect (Jab click karein) */\n"
"QPushButton:pressed {\n"
"    background-color: #2D2D30;\n"
"}"));
        pushButton_reset = new QPushButton(frame);
        pushButton_reset->setObjectName("pushButton_reset");
        pushButton_reset->setGeometry(QRect(60, 400, 211, 51));
        pushButton_reset->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color:#4E0707;  \n"
"    color: white;\n"
"    border: 1px solid #610C04;\n"
"    border-radius: 5px;\n"
"    padding: 10px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #710C04;    \n"
"    border: 1px solid #A91B0D;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #900603;\n"
"}"));
        pushButton_generate = new QPushButton(frame);
        pushButton_generate->setObjectName("pushButton_generate");
        pushButton_generate->setGeometry(QRect(60, 220, 471, 51));
        pushButton_generate->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #1E2235; \n"
"    color: white;\n"
"    border: 1px solid #151E3d;\n"
"    border-radius: 5px;\n"
"    padding: 10px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #151E3D; \n"
"    border: 1px solid #241571;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #051094;\n"
"}"));
        pushButton_viewReport = new QPushButton(frame);
        pushButton_viewReport->setObjectName("pushButton_viewReport");
        pushButton_viewReport->setGeometry(QRect(60, 310, 471, 51));
        pushButton_viewReport->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #1E2235; \n"
"    color: white;\n"
"    border: 1px solid #151E3d;\n"
"    border-radius: 5px;\n"
"    padding: 10px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #151E3D; \n"
"    border: 1px solid #241571;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #051094;\n"
"}"));
        label = new QLabel(frame);
        label->setObjectName("label");
        label->setGeometry(QRect(90, 20, 501, 71));
        label->setStyleSheet(QString::fromUtf8("font: 26pt \"Segoe UI\";\n"
"color: #E0E6F2;\n"
"border: none;"));
        pushButton_viewHistory = new QPushButton(frame);
        pushButton_viewHistory->setObjectName("pushButton_viewHistory");
        pushButton_viewHistory->setGeometry(QRect(60, 510, 471, 51));
        pushButton_viewHistory->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #1E2235; \n"
"    color: white;\n"
"    border: 1px solid #151E3d;\n"
"    border-radius: 5px;\n"
"    padding: 10px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #151E3D; \n"
"    border: 1px solid #241571;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #051094;\n"
"}"));
        pushButton_exit = new QPushButton(frame);
        pushButton_exit->setObjectName("pushButton_exit");
        pushButton_exit->setGeometry(QRect(310, 400, 221, 51));
        pushButton_exit->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color:#4E0707;  \n"
"    color: white;\n"
"    border: 1px solid #610C04;\n"
"    border-radius: 5px;\n"
"    padding: 10px;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #710C04;    \n"
"    border: 1px solid #A91B0D;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #900603;\n"
"}"));
        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        pushButton_chooseFile2->setText(QCoreApplication::translate("MainWindow", "Choose File 2", nullptr));
        pushButton_chooseFile1->setText(QCoreApplication::translate("MainWindow", "Choose File 1", nullptr));
        pushButton_reset->setText(QCoreApplication::translate("MainWindow", "Reset", nullptr));
        pushButton_generate->setText(QCoreApplication::translate("MainWindow", "Generate Plagiarism", nullptr));
        pushButton_viewReport->setText(QCoreApplication::translate("MainWindow", "View Report", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "PLAGIARISM DETECTOR", nullptr));
        pushButton_viewHistory->setText(QCoreApplication::translate("MainWindow", "View History", nullptr));
        pushButton_exit->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
