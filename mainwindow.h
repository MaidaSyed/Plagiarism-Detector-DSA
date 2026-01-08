#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include "plagiarismlogic.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_chooseFile1_clicked();
    void on_pushButton_chooseFile2_clicked();
    void on_pushButton_generate_clicked();
    void on_pushButton_reset_clicked();
    void on_pushButton_viewReport_clicked();
    void on_pushButton_exit_clicked();
    void on_pushButton_viewHistory_clicked();
    void saveReportToHistory(const ReportData &report);

private:
    Ui::MainWindow *ui;

    QString filePath1;
    QString filePath2;
    ReportData lastReport; // Store last generated report data

    void clearUploads();

    QString getTextFromFile(QString filePath);
};
#endif // MAINWINDOW_H
