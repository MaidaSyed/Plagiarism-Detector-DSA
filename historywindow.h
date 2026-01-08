#ifndef HISTORYWINDOW_H
#define HISTORYWINDOW_H

#include <QDialog>

namespace Ui {
class HistoryWindow;
}

class HistoryWindow : public QDialog
{
    Q_OBJECT

public:
    explicit HistoryWindow(QWidget *parent = nullptr);
    ~HistoryWindow();

private slots:
    void on_pushButton_close_clicked();

private:
    Ui::HistoryWindow *ui;
    void loadReportsList();
    void displayReport(const QString &filePath);
};

#endif // HISTORYWINDOW_H
