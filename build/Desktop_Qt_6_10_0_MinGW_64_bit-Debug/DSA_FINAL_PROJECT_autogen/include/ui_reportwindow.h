/********************************************************************************
** Form generated from reading UI file 'reportwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REPORTWINDOW_H
#define UI_REPORTWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ReportWindow
{
public:
    QWidget *widget_chart;
    QFrame *frame;
    QPushButton *pushButton_downloadReport;
    QTextEdit *textEdit_highlight;
    QLabel *label_complexity;
    QTextBrowser *textBrowser;
    QLabel *label;

    void setupUi(QDialog *ReportWindow)
    {
        if (ReportWindow->objectName().isEmpty())
            ReportWindow->setObjectName("ReportWindow");
        ReportWindow->resize(1304, 737);
        ReportWindow->setMinimumSize(QSize(0, 300));
        ReportWindow->setStyleSheet(QString::fromUtf8("background-color: #1E2235;\n"
"color: #fff;"));
        widget_chart = new QWidget(ReportWindow);
        widget_chart->setObjectName("widget_chart");
        widget_chart->setGeometry(QRect(30, 290, 171, 161));
        frame = new QFrame(ReportWindow);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(340, 60, 681, 621));
        frame->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color:   #2A2E45;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    padding: 10px;  \n"
"}\n"
""));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        pushButton_downloadReport = new QPushButton(frame);
        pushButton_downloadReport->setObjectName("pushButton_downloadReport");
        pushButton_downloadReport->setGeometry(QRect(30, 550, 321, 51));
        pushButton_downloadReport->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #241571; \n"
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
        textEdit_highlight = new QTextEdit(frame);
        textEdit_highlight->setObjectName("textEdit_highlight");
        textEdit_highlight->setGeometry(QRect(370, 100, 281, 321));
        textEdit_highlight->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: #1E2235;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    color: #fff;\n"
"    padding: 5px;  \n"
"}\n"
""));
        textEdit_highlight->setReadOnly(true);
        label_complexity = new QLabel(frame);
        label_complexity->setObjectName("label_complexity");
        label_complexity->setGeometry(QRect(370, 440, 281, 161));
        label_complexity->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: #1E2235;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    color: #fff;\n"
"    padding: 5px;  \n"
"}\n"
""));
        textBrowser = new QTextBrowser(frame);
        textBrowser->setObjectName("textBrowser");
        textBrowser->setGeometry(QRect(30, 100, 321, 431));
        textBrowser->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: #1E2235;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    color: #fff;\n"
"    padding: 5px;  \n"
"}\n"
""));
        label = new QLabel(frame);
        label->setObjectName("label");
        label->setGeometry(QRect(120, 10, 541, 81));
        label->setStyleSheet(QString::fromUtf8("font: 26pt \"Segoe UI\";\n"
"color: #E0E6F2;\n"
"border: none;"));
        frame->raise();
        widget_chart->raise();

        retranslateUi(ReportWindow);

        QMetaObject::connectSlotsByName(ReportWindow);
    } // setupUi

    void retranslateUi(QDialog *ReportWindow)
    {
        ReportWindow->setWindowTitle(QCoreApplication::translate("ReportWindow", "Dialog", nullptr));
        pushButton_downloadReport->setText(QCoreApplication::translate("ReportWindow", "download report", nullptr));
        label_complexity->setText(QString());
        label->setText(QCoreApplication::translate("ReportWindow", "Generated Report Window", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ReportWindow: public Ui_ReportWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REPORTWINDOW_H
