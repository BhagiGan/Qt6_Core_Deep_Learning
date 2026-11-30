#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QList>
#include <QTimer>
#include <QWidget>

class QLabel;

class MainWindow : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void updateCpuUsage();

private:
    QLabel *cpuLabel;
    QLabel *historyLabel;
    QTimer *timer;
    QList<int> cpuHistory;
};

#endif
