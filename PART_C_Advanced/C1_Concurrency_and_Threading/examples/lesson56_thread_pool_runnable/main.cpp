#include <QCoreApplication>
#include <QDebug>
#include <QFuture>
#include <QRunnable>
#include <QThread>
#include <QThreadPool>
#include <QtConcurrent>

class MonitoringTask : public QRunnable
{
public:
    explicit MonitoringTask(int id) : m_id(id) {}

    void run() override
    {
        qDebug() << "QRunnable task" << m_id
                 << "running on thread" << QThread::currentThread();
    }

private:
    int m_id;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QThreadPool *globalPool = QThreadPool::globalInstance();
    qDebug() << "Global pool max threads:" << globalPool->maxThreadCount();

    // Dedicated pool for monitoring work
    QThreadPool monitoringPool;
    monitoringPool.setMaxThreadCount(3);
    monitoringPool.setExpiryTimeout(30000);

    for (int i = 1; i <= 4; ++i) {
        monitoringPool.start(new MonitoringTask(i)); // autoDelete is true by default
    }

    QFuture<int> metricFuture = QtConcurrent::run(&monitoringPool, []() {
        qDebug() << "QtConcurrent task running on dedicated pool thread"
                 << QThread::currentThread();
        return 42;
    });

    monitoringPool.waitForDone();
    qDebug() << "Concurrent result from dedicated pool:" << metricFuture.result();

    return 0;
}
