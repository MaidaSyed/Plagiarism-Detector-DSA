#ifndef REPORTWINDOW_H
#define REPORTWINDOW_H

#include <QDialog>
#include "plagiarismlogic.h"

namespace Ui {
class ReportWindow;
}

class ReportWindow : public QDialog
{
    Q_OBJECT

public:
    explicit ReportWindow(QWidget *parent = nullptr);
    ~ReportWindow();

    void setReportData(const ReportData &data);

protected:

private slots:
    void on_pushButton_downloadReport_clicked();

private:
    Ui::ReportWindow *ui;
    ReportData currentReport;
};

#endif
