//mainwindow.cpp
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "plagiarismlogic.h"
#include <QFileDialog>
#include <QDir>
#include <QFile>
#include <QMessageBox>
#include <QFileInfo>
#include <QDateTime>
#include "reportwindow.h"
#include "historywindow.h"
#include <QInputDialog>
#include <QProcess>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //Disable Generate and View until files are ready
    ui->pushButton_generate->setEnabled(false);
    ui->pushButton_viewReport->setEnabled(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_chooseFile1_clicked()
{
    //allowed files
    QString filter = "All Supported (*.txt *.cpp *.pdf *.docx);;Text (*.txt);;Code (*.cpp);;Docs (*.pdf *.docx)";
    QString filePath = QFileDialog::getOpenFileName(this, "Select First File", QDir::homePath(), filter);

    if (filePath.isEmpty()) return;

    QString fileName = QFileInfo(filePath).fileName();
    QString destPath = QDir::currentPath() + "/uploads/" + fileName;

    // Folder check
    QDir dir;
    if (!dir.exists(QDir::currentPath() + "/uploads")) dir.mkpath(QDir::currentPath() + "/uploads");

    if (QFile::exists(destPath)) QFile::remove(destPath); // remove old files

    if (QFile::copy(filePath, destPath)) {
        ui->pushButton_chooseFile1->setText(fileName);
        filePath1 = destPath;
    }

    if (!filePath1.isEmpty() && !filePath2.isEmpty())
        ui->pushButton_generate->setEnabled(true);
}

void MainWindow::on_pushButton_chooseFile2_clicked()
{
    QString filter = "All Supported (*.txt *.cpp *.pdf *.docx);;Text (*.txt);;Code (*.cpp);;Docs (*.pdf *.docx)";
    QString filePath = QFileDialog::getOpenFileName(this, "Select Second File", QDir::homePath(), filter);

    if (filePath.isEmpty()) return;

    QString fileName = QFileInfo(filePath).fileName();
    QString destPath = QDir::currentPath() + "/uploads/" + fileName;

    QDir dir;
    if (!dir.exists(QDir::currentPath() + "/uploads")) dir.mkpath(QDir::currentPath() + "/uploads");

    if (QFile::exists(destPath)) QFile::remove(destPath);

    if (QFile::copy(filePath, destPath)) {
        ui->pushButton_chooseFile2->setText(fileName);
        filePath2 = destPath;
    }

    if (!filePath1.isEmpty() && !filePath2.isEmpty())
        ui->pushButton_generate->setEnabled(true);
}

void MainWindow::on_pushButton_generate_clicked()
{
    if (filePath1.isEmpty() || filePath2.isEmpty()) {
        QMessageBox::warning(this, "Error", "Please choose both files first!");
        return;
    }

    //validation
    QFileInfo fi1(filePath1);
    QFileInfo fi2(filePath2);
    if (fi1.suffix().toLower() != fi2.suffix().toLower()) { //need to be same type
        QMessageBox::critical(this, "Format Mismatch",
                              "Both files must have the same format!\nFile 1 is ." + fi1.suffix() +
                                  "\nFile 2 is ." + fi2.suffix());
        return;
    }

    this->setCursor(Qt::WaitCursor);

    //extract text
    QString originalText1 = getTextFromFile(filePath1);
    QString originalText2 = getTextFromFile(filePath2);

    if (originalText1.isEmpty() || originalText2.isEmpty()) {
        this->setCursor(Qt::ArrowCursor);
        QMessageBox::warning(this, "Error", "Could not read text.");
        return;
    }

    //Temp files
    QString tempDir = QDir::currentPath() + "/uploads";
    if (!QDir(tempDir).exists()) QDir().mkpath(tempDir);

    QString ext1 = fi1.suffix();
    QString ext2 = fi2.suffix();

    // Create temp files WITH that extension
    QString temp1 = tempDir + "/temp_1." + ext1;
    QString temp2 = tempDir + "/temp_2." + ext2;


    // Write the extracted text into these files
    QFile f1(temp1); if(f1.open(QIODevice::WriteOnly)) { f1.write(originalText1.toUtf8()); f1.close(); }
    QFile f2(temp2); if(f2.open(QIODevice::WriteOnly)) { f2.write(originalText2.toUtf8()); f2.close(); }

    this->setCursor(Qt::ArrowCursor);

    //run algorithm (it passes .cpp if the original was .cpp)
    lastReport = runPlagiarismCheck(temp1.toStdString(), temp2.toStdString());

    if (lastReport.message.find("Error") != std::string::npos) {
        QMessageBox::warning(this, "Error", QString::fromStdString(lastReport.message));
        return;
    }

    // in report object, set the file name (runPlagiarismCheck sets names to temp)
    lastReport.file1Name = fi1.fileName().toStdString();
    lastReport.file2Name = fi2.fileName().toStdString();

    saveReportToHistory(lastReport);

    ReportWindow *reportWin = new ReportWindow(this);
    reportWin->setReportData(lastReport);
    reportWin->setModal(true);
    reportWin->exec();

    ui->pushButton_viewReport->setEnabled(true);
}

void MainWindow::on_pushButton_reset_clicked()
{
    //remove file names
    ui->pushButton_chooseFile1->setText("Choose File 1");
    ui->pushButton_chooseFile2->setText("Choose File 2");

    //enable and disable buttons (original settings)
    ui->pushButton_chooseFile1->setEnabled(true);
    ui->pushButton_chooseFile2->setEnabled(true);
    ui->pushButton_generate->setEnabled(false);
    ui->pushButton_viewReport->setEnabled(false);

    // Backend variables clear
    clearUploads();
    filePath1.clear();
    filePath2.clear();

    QMessageBox::information(this, "Reset", "All files cleared! Ready for new check.");
}

void MainWindow::on_pushButton_viewReport_clicked()
{
    if (lastReport.totalLines == 0) {
        QMessageBox::warning(this, "No Report", "Please generate a report first!");
        return;
    }

    ReportWindow *reportWin = new ReportWindow(this);
    reportWin->setReportData(lastReport);
    reportWin->setModal(true);
    reportWin->exec();
}

void MainWindow::clearUploads()
{
    QString uploadDir = QDir::currentPath() + "/uploads";
    QDir dir(uploadDir);
    if (dir.exists()) {
        QStringList files = dir.entryList(QDir::Files);
        for (const QString &file : files)
            dir.remove(file);
    }
}

void MainWindow::on_pushButton_exit_clicked()
{
    clearUploads();
    this->close();
}


void MainWindow::on_pushButton_viewHistory_clicked()
{
    bool ok1, ok2;
    QString username = QInputDialog::getText(
        this, "Admin Login", "Enter admin username:",
        QLineEdit::Normal, "", &ok1
        );

    if (!ok1 || username.isEmpty()) {
        QMessageBox::warning(this, "Canceled", "Login canceled.");
        return;
    }

    QString password = QInputDialog::getText(
        this, "Admin Login", "Enter admin password:",
        QLineEdit::Password, "", &ok2
        );

    if (!ok2 || password.isEmpty()) {
        QMessageBox::warning(this, "Canceled", "Login canceled.");
        return;
    }

    if (username != "admin" || password != "admin123") {
        QMessageBox::critical(this, "Access Denied", "Incorrect username or password!");
        return;
    }

    HistoryWindow *hw = new HistoryWindow(this);
    hw->setModal(true);
    hw->exec();
}

QString MainWindow::getTextFromFile(QString filePath)
{
    QFileInfo fi(filePath);
    QString ext = fi.suffix().toLower();

    // Python script path
    QString scriptPath;

#ifdef SOURCE_PATH
    scriptPath = QString(SOURCE_PATH) + "/text_extractor.py";
#else
    scriptPath = QCoreApplication::applicationDirPath() + "/text_extractor.py";
#endif

    if (!QFile::exists(scriptPath)) {
        return "Error: Python script not found at " + scriptPath;
    }

    QProcess process;
    QStringList params;
    params << scriptPath << filePath;

    process.start("python", params);

    // Increase timeout for large files
    if (!process.waitForFinished(10000)) {
        return "Error: Python script timeout at " + scriptPath;
    }

    QString output = process.readAllStandardOutput();
    QString error = process.readAllStandardError();

    if (!error.isEmpty()) {
        qWarning() << "Python error:" << error;
    }

    if (output.isEmpty()) {
        return "Error: Could not read text from file " + filePath;
    }

    return output;
}

void MainWindow::saveReportToHistory(const ReportData &report)
{
    QString testingDir = QDir::currentPath() + "/testing";
    QDir dir;
    if (!dir.exists(testingDir)) dir.mkpath(testingDir);

    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString fileName = testingDir + "/Report_" + timestamp + ".txt";

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        // If failed, inform but don't block normal flow
        qWarning("Failed to write history file: %s", qPrintable(fileName));
        return;
    }

    QTextStream out(&file);

    //SAVING FORMAT
    out << "====================================\n";
    out << "📋  DETAILED PLAGIARISM REPORT\n";
    out << "====================================\n\n";

    // File Metadata
    out << "🗂  File 1:       " << QString::fromStdString(report.file1Name) << "\n";
    out << "🗂  File 2:       " << QString::fromStdString(report.file2Name) << "\n";
    out << "🕓 Generated on: " << QDateTime::currentDateTime().toString("dd MMM yyyy, hh:mm:ss") << "\n\n";

    // Statistics Section
    out << "📊  STATISTICS\n";
    out << "------------------------------------------------------\n";
    out << "   🔹 Total Lines:         " << report.totalLines << "\n";
    out << "   🔹 Exact Matches:       " << report.exactMatches << "\n";
    out << "   🔹 Partial Matches:     " << report.partialMatches << "\n";
    out << "   🔹 Different Lines:     " << report.different << "\n";
    out << "   🔹 Avg Word Similarity: " << QString::number(report.avgWordSim, 'f', 2) << "%\n\n";

    // Final Results
    out << "------------------------------------------------------\n";
    out << "🎯  FINAL SCORE: " << QString::number(report.score, 'f', 2) << "%\n";
    out << "📝  CONCLUSION:  " << QString::fromStdString(report.message) << "\n";
    out << "====================================\n\n";

    out << "---- HIGHLIGHTED HTML (rendered in UI) ----\n";
    out << QString::fromStdString(report.htmlHighlighted) << "\n";

    file.close();
}
