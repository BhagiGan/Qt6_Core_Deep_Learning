#include <QCoreApplication>
#include <QDebug>
#include <QFutureWatcher>
#include <QList>
#include <QObject>
#include <QThread>
#include <QTimer>
#include <QtConcurrent>

class DeviceWorker : public QObject
{
    Q_OBJECT

public:
    explicit DeviceWorker(QObject *parent = nullptr) : QObject(parent) {}

public slots:
    void startMonitoring()
    {
        qDebug() << "DeviceWorker started on thread:" << QThread::currentThread();

        m_timer = new QTimer(this);
        connect(m_timer, &QTimer::timeout, this, [this]() {
            ++m_ticks;
            emit statusChanged(QString("Heartbeat #%1").arg(m_ticks));

            if (m_ticks >= 3) {
                stopMonitoring();
            }
        });
        m_timer->start(200);
    }

    void stopMonitoring()
    {
        if (m_timer) {
            m_timer->stop();
        }
        qDebug() << "DeviceWorker stopped cleanly on thread:" << QThread::currentThread();
        emit finished();
    }

signals:
    void statusChanged(const QString &status);
    void finished();

private:
    QTimer *m_timer = nullptr;
    int m_ticks = 0;
};

double calculateAverage(const QList<int> &values)
{
    if (values.isEmpty()) {
        return 0.0;
    }

    double total = 0.0;
    for (int value : values) {
        total += value;
    }
    return total / values.size();
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "Main thread:" << QThread::currentThread();

    // 1. Task-based work: QtConcurrent::run + QFutureWatcher
    QList<int> responseTimes = {120, 150, 180, 100, 200};
    auto *avgWatcher = new QFutureWatcher<double>(&app);
    QObject::connect(avgWatcher, &QFutureWatcher<double>::finished,
                     [avgWatcher]() {
        qDebug() << "Average response time (QtConcurrent):" << avgWatcher->result() << "ms";
    });
    avgWatcher->setFuture(QtConcurrent::run([responseTimes]() {
        return calculateAverage(responseTimes);
    }));

    // 2. Event-driven background service: QThread + moveToThread()
    auto *workerThread = new QThread(&app);
    auto *worker = new DeviceWorker(); // No parent before moveToThread()
    worker->moveToThread(workerThread);

    QObject::connect(workerThread, &QThread::started,
                     worker, &DeviceWorker::startMonitoring);
    QObject::connect(worker, &DeviceWorker::statusChanged,
                     [](const QString &status) {
        qDebug() << "[Main received signal]" << status << "on" << QThread::currentThread();
    });
    QObject::connect(worker, &DeviceWorker::finished,
                     workerThread, &QThread::quit);
    QObject::connect(workerThread, &QThread::finished,
                     worker, &QObject::deleteLater);
    QObject::connect(workerThread, &QThread::finished,
                     &app, &QCoreApplication::quit);

    workerThread->start();

    int code = app.exec();
    workerThread->wait();
    return code;
}

#include "main.moc"
