//historywindow.cpp
#include "historywindow.h"
#include "ui_historywindow.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

HistoryWindow::HistoryWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HistoryWindow)
{
    ui->setupUi(this);

    loadReportsList();// Load list of saved reports
}

HistoryWindow::~HistoryWindow()
{
    delete ui;
}

void HistoryWindow::on_pushButton_close_clicked()
{
    this->close();
}

void HistoryWindow::loadReportsList()
{
    QString reportsDir = QDir::currentPath() + "/testing";
    QDir dir(reportsDir);

    if (!dir.exists()) {
        QMessageBox::information(this, "No Reports", "No reports folder found.");
        return;
    }

    QStringList reportFiles = dir.entryList(QStringList() << "Report_*.txt", QDir::Files, QDir::Time);
    ui->listWidget_reports->clear();
    ui->listWidget_reports->addItems(reportFiles);

    //display first report if available
    if (!reportFiles.isEmpty()) {
        displayReport(reportsDir + "/" + reportFiles.first());
    }

    // Connect selection change
    connect(ui->listWidget_reports, &QListWidget::currentTextChanged, this, [=](const QString &fileName){
        displayReport(reportsDir + "/" + fileName);
    });
}

void HistoryWindow::displayReport(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Failed to open report: " + filePath);
        return;
    }

    QTextStream in(&file);
    QString summaryText;
    QString htmlText;
    bool readingHtml = false;

    //Read the file line by line to separate the summary and the HTML
    while (!in.atEnd()) {
        QString line = in.readLine();

        if (line.startsWith("---- HIGHLIGHTED HTML (rendered in UI) ----")) {
            //Found the marker for the HTML start
            readingHtml = true;
            continue;
        }

        if (readingHtml)
            htmlText += line + "\n"; // HTML content
        else
            summaryText += line + "\n"; // plain text summary

    }
    file.close();

    //summary in the plain text browser
    ui->textBrowser->setPlainText(summaryText);

    //HIGHLIGHTED HTML in the new text edit
    ui->textEdit_highlight->setHtml(htmlText.trimmed());
}
