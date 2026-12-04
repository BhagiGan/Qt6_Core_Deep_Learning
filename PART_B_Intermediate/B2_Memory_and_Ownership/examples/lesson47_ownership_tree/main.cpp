#include <QApplication>
#include <QDebug>
#include <QMainWindow>
#include <QPointer>
#include <QPushButton>
#include <QTimer>

class SystemMonitor : public QObject {
    Q_OBJECT

public:
    explicit SystemMonitor(QObject *parent = nullptr)
        : QObject(parent) {
        timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, &SystemMonitor::updateSystem);
        timer->start(1000);
        qDebug() << "SystemMonitor created";
    }

    ~SystemMonitor() override {
        qDebug() << "SystemMonitor destroyed";
    }

private slots:
    void updateSystem() {
        qDebug() << "System information updated";
    }

private:
    QTimer *timer = nullptr;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr)
        : QMainWindow(parent) {
        auto *button = new QPushButton("Stop Monitor", this);
        monitor = new SystemMonitor(this);

        setCentralWidget(button);
        connect(button, &QPushButton::clicked, this, [this]() {
            if (monitor) {
                monitor->deleteLater();
            } else {
                qDebug() << "Monitor already destroyed (QPointer is null)";
            }
        });

        resize(400, 200);
    }

private:
    QPointer<SystemMonitor> monitor;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}

#include "main.moc"
