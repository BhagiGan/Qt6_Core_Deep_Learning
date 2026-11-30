#include "MainWindow.h"
#include <QLabel>
#include <QRandomGenerator>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent) {
    setWindowTitle("System Monitor");
    resize(400, 250);

    cpuLabel = new QLabel("CPU Usage: --%", this);
    historyLabel = new QLabel("History: Waiting...", this);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(cpuLabel);
    layout->addWidget(historyLabel);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateCpuUsage);
    timer->start(1000);

    updateCpuUsage();
}

void MainWindow::updateCpuUsage() {
    int cpuUsage = QRandomGenerator::global()->bounded(101);
    cpuLabel->setText(QString("CPU Usage: %1%").arg(cpuUsage));

    cpuHistory.append(cpuUsage);
    if (cpuHistory.size() > 10) {
        cpuHistory.removeFirst();
    }

    QString history;
    for (int value : cpuHistory) {
        history += QString::number(value) + "% ";
    }
    historyLabel->setText("History: " + history);
}
