/********************************************************************************
** Form generated from reading UI file 'historywindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HISTORYWINDOW_H
#define UI_HISTORYWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QTextEdit>

QT_BEGIN_NAMESPACE

class Ui_HistoryWindow
{
public:
    QFrame *frame;
    QTextEdit *textEdit_highlight;
    QPushButton *pushButton_close;
    QListWidget *listWidget_reports;
    QTextBrowser *textBrowser;
    QLabel *label;

    void setupUi(QDialog *HistoryWindow)
    {
        if (HistoryWindow->objectName().isEmpty())
            HistoryWindow->setObjectName("HistoryWindow");
        HistoryWindow->resize(1255, 706);
        HistoryWindow->setStyleSheet(QString::fromUtf8("background-color: #1E2235;\n"
"color: #fff;"));
        frame = new QFrame(HistoryWindow);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(70, 50, 1111, 591));
        frame->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color:   #2A2E45;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    padding: 10px;  \n"
"}\n"
""));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        textEdit_highlight = new QTextEdit(frame);
        textEdit_highlight->setObjectName("textEdit_highlight");
        textEdit_highlight->setGeometry(QRect(800, 120, 281, 431));
        textEdit_highlight->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: #1E2235;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    color: #fff;\n"
"    padding: 5px;  \n"
"}\n"
""));
        textEdit_highlight->setReadOnly(true);
        pushButton_close = new QPushButton(frame);
        pushButton_close->setObjectName("pushButton_close");
        pushButton_close->setGeometry(QRect(340, 490, 431, 61));
        pushButton_close->setStyleSheet(QString::fromUtf8("QPushButton {\n"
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
        listWidget_reports = new QListWidget(frame);
        listWidget_reports->setObjectName("listWidget_reports");
        listWidget_reports->setGeometry(QRect(30, 120, 281, 431));
        listWidget_reports->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: #1E2235;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    color: #fff;\n"
"    padding: 5px;  \n"
"}\n"
""));
        textBrowser = new QTextBrowser(frame);
        textBrowser->setObjectName("textBrowser");
        textBrowser->setGeometry(QRect(340, 120, 431, 341));
        textBrowser->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: #1E2235;\n"
"    border-radius: 20px;\n"
"    border: 1px solid #151E3D;\n"
"    color: #fff;\n"
"    padding: 5px;  \n"
"    font-size: 15px;\n"
"}\n"
""));
        label = new QLabel(frame);
        label->setObjectName("label");
        label->setGeometry(QRect(300, 20, 631, 81));
        label->setStyleSheet(QString::fromUtf8("font: 26pt \"Segoe UI\";\n"
"color: #E0E6F2;\n"
"border: none;"));

        retranslateUi(HistoryWindow);

        QMetaObject::connectSlotsByName(HistoryWindow);
    } // setupUi

    void retranslateUi(QDialog *HistoryWindow)
    {
        HistoryWindow->setWindowTitle(QCoreApplication::translate("HistoryWindow", "Dialog", nullptr));
        pushButton_close->setText(QCoreApplication::translate("HistoryWindow", "Close", nullptr));
        textBrowser->setHtml(QCoreApplication::translate("HistoryWindow", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:15px; font-weight:400; font-style:normal;\">\n"
"<p style=\"-qt-paragraph-type:empty; margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px; font-size:9pt;\"><br /></p></body></html>", nullptr));
        label->setText(QCoreApplication::translate("HistoryWindow", "All Reports Generated History", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HistoryWindow: public Ui_HistoryWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HISTORYWINDOW_H
