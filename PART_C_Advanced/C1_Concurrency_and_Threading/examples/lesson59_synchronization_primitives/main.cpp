#include <QCoreApplication>
#include <QDebug>
#include <QFuture>
#include <QMutex>
#include <QMutexLocker>
#include <QQueue>
#include <QReadLocker>
#include <QReadWriteLock>
#include <QSemaphore>
#include <QThread>
#include <QWaitCondition>
#include <QWriteLocker>
#include <QtConcurrent>

class EventCounter
{
public:
    void increment()
    {
        QMutexLocker locker(&m_mutex);
        ++m_totalEvents;
    }

    int total()
    {
        QMutexLocker locker(&m_mutex);
        return m_totalEvents;
    }

private:
    int m_totalEvents = 0;
    QMutex m_mutex;
};

class MetricsStore
{
public:
    void update(int cpu, int memory)
    {
        QWriteLocker locker(&m_lock);
        m_cpuUsage = cpu;
        m_memoryUsage = memory;
    }

    void printSnapshot()
    {
        QReadLocker locker(&m_lock);
        qDebug() << "MetricsSnapshot -> CPU:" << m_cpuUsage << "% | Memory:" << m_memoryUsage << "%";
    }

private:
    QReadWriteLock m_lock;
    int m_cpuUsage = 0;
    int m_memoryUsage = 0;
};

class WorkQueue
{
public:
    void addTask(int task)
    {
        {
            QMutexLocker locker(&m_mutex);
            m_tasks.enqueue(task);
        }
        m_condition.wakeOne();
    }

    int getTask()
    {
        QMutexLocker locker(&m_mutex);
        while (m_tasks.isEmpty()) {
            m_condition.wait(&m_mutex);
        }
        return m_tasks.dequeue();
    }

private:
    QMutex m_mutex;
    QWaitCondition m_condition;
    QQueue<int> m_tasks;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // 1. QMutex + QMutexLocker
    EventCounter counter;
    QFuture<void> f1 = QtConcurrent::run([&counter]() {
        for (int i = 0; i < 1000; ++i) counter.increment();
    });
    QFuture<void> f2 = QtConcurrent::run([&counter]() {
        for (int i = 0; i < 1000; ++i) counter.increment();
    });
    f1.waitForFinished();
    f2.waitForFinished();
    qDebug() << "Expected 2000, EventCounter total:" << counter.total();

    // 2. QReadWriteLock
    MetricsStore store;
    store.update(42, 68);
    store.printSnapshot();

    // 3. QSemaphore
    QSemaphore fileSlots(3);
    fileSlots.acquire();
    qDebug() << "Semaphore acquired, remaining permits:" << fileSlots.available();
    fileSlots.release();

    // 4. QWaitCondition producer-consumer
    WorkQueue queue;
    QFuture<void> consumer = QtConcurrent::run([&queue]() {
        qDebug() << "Consumer popped task:" << queue.getTask();
    });
    QThread::msleep(50);
    queue.addTask(99);
    consumer.waitForFinished();

    return 0;
}
