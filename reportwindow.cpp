//reportwindow.cpp
#include "reportwindow.h"
#include "ui_reportwindow.h"
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QStandardPaths>
#include <QPdfWriter>
#include <QMessageBox>
#include <QDateTime>
#include <QFileDialog>

ReportWindow::ReportWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ReportWindow)
{
    ui->setupUi(this);
    setWindowTitle("Plagiarism Report");
}

ReportWindow::~ReportWindow()
{
    delete ui;
}

void ReportWindow::setReportData(const ReportData &data)
{
    currentReport = data;

    QString summary =

        "<html><body>"

        // --- Header ---
        "<h2 align='center' style='margin-bottom: 5px; font-size: 16pt;'>📋 Detailed Plagiarism Report</h2>"

        "<hr style='margin-top: 0; margin-bottom: 10px; border-color: #555;'>"

        // --- File Metadata ---
        "<table width='96%' cellspacing='0' cellpadding='2' style='margin-bottom: 10px;'>"
        "<tr>"

        "   <td style='white-space: nowrap; font-weight: bold; vertical-align: top;'>🗂 File 1:</td>"
        "   <td style='word-wrap: break-word; padding-left: 5px;'>" + QString::fromStdString(data.file1Name) + "</td>"
                                                   "</tr>"
                                                   "<tr>"

                                                   "   <td style='white-space: nowrap; font-weight: bold; vertical-align: top;'>🗂 File 2:</td>"
                                                   "   <td style='word-wrap: break-word; padding-left: 5px;'>" + QString::fromStdString(data.file2Name) + "</td>"
                                                   "</tr>"
                                                   "<tr>"

                                                   "   <td colspan='2' style='padding-top: 5px; font-size: 10pt; color: #aaaaaa;'>"
                                                   "       🕓 Generated: " + QDateTime::currentDateTime().toString("dd MMM yyyy, hh:mm:ss") +
        "   </td>"
        "</tr>"
        "</table>"

        // --- Statistics Section ---
        "<h3 style='margin: 0 0 5px 0; font-size: 13pt;'>📊 Statistics</h3>"
        "<table width='96%' cellspacing='0' cellpadding='2'>"
        "<tr>"

        "   <td style='white-space: nowrap;'>🔹 <b>Total Lines:</b></td>"
        "   <td style='padding-left: 10px;'>" + QString::number(data.totalLines) + "</td>"
                                             "</tr>"
                                             "<tr>"
                                             "   <td style='white-space: nowrap;'>🔹 <b>Exact Matches:</b></td>"
                                             "   <td style='padding-left: 10px;'>" + QString::number(data.exactMatches) + "</td>"
                                               "</tr>"
                                               "<tr>"
                                               "   <td style='white-space: nowrap;'>🔹 <b>Partial Matches:</b></td>"
                                               "   <td style='padding-left: 10px;'>" + QString::number(data.partialMatches) + "</td>"
                                                 "</tr>"
                                                 "<tr>"
                                                 "   <td style='white-space: nowrap;'>🔹 <b>Different Lines:</b></td>"
                                                 "   <td style='padding-left: 10px;'>" + QString::number(data.different) + "</td>"
                                            "</tr>"
                                            "<tr>"
                                            "   <td style='white-space: nowrap;'>🔹 <b>Avg Similarity:</b></td>"
                                            "   <td style='padding-left: 10px;'>" + QString::number(data.avgWordSim, 'f', 2) + "%</td>"
                                                     "</tr>"
                                                     "</table>"


                                                     "<hr style='margin-top: 10px; margin-bottom: 10px; border-color: #555;'>"

                                                     // --- Final Results ---
                                                     "<div style='margin-top: 0;'>"

                                                     "<span style='font-size: 14pt; font-weight: bold; color: #FF5252;'>🎯 Final Score: " + QString::number(data.score, 'f', 2) + "%</span>"
                                                "<br>"

                                                "<span style='font-size: 11pt;'><b>📝 Conclusion:</b> <i>" + QString::fromStdString(data.message) + "</i></span>"
                                                 "</div>"

                                                 "</body></html>";
    ui->textBrowser->setHtml(summary);

    //HIGHLIGHT PANEL
    if (ui->textEdit_highlight)
        ui->textEdit_highlight->setHtml(QString::fromStdString(data.htmlHighlighted));

    //COMPLEXITY LABEL
    if (ui->label_complexity)
    {
        QString complexityText =
            QString("⚡ Algorithm Efficiency Analysis:\n"
                    "Naive Approach (O(N*M)): %1 ms\n"
                    "KMP Approach (O(N+M)): %2 ms\n"
                    "Conclusion: KMP is %3x Faster!")
                .arg(data.timeNaive)
                .arg(data.timeKMP)
                .arg(data.timeNaive / (data.timeKMP + 0.0001), 0, 'f', 1);

        ui->label_complexity->setText(complexityText);
    }
    update();
}

//DOWNLOAD REPORT
void ReportWindow::on_pushButton_downloadReport_clicked()
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");

    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
    if (defaultPath.isEmpty()) defaultPath = QDir::homePath();

    QString defaultFileName = defaultPath + "/Plagiarism_Report_" + timestamp + ".pdf";

    QString filePathPdf = QFileDialog::getSaveFileName(
        this,
        "Save Report as PDF",
        defaultFileName,
        "PDF Files (*.pdf);;All Files (*)"
        );

    if (filePathPdf.isEmpty()) return;


    //combine summary and highlighted panel
    QString finalHtml;

    //Summary
    finalHtml += "<h2>📄 Plagiarism Summary</h2>";
    finalHtml += ui->textBrowser->toHtml();
    finalHtml += "<br><hr><br>";

    //Highlighted Comparison
    if (ui->textEdit_highlight)
    {
        finalHtml += "<h2>🔍 Matched Text (Exact + Partial)</h2>";
        finalHtml += ui->textEdit_highlight->toHtml();
    }


    // WRITE PDF
    QPdfWriter pdfWriter(filePathPdf);
    pdfWriter.setPageSize(QPageSize(QPageSize::A4));
    pdfWriter.setPageMargins(QMarginsF(30, 30, 30, 30));

    QTextDocument doc;
    doc.setHtml(finalHtml);
    doc.print(&pdfWriter);

    QMessageBox::information(
        this,
        "Report Saved",
        "✅ Full PDF report saved:\n" + filePathPdf
        );
}
