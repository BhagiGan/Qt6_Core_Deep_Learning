#include <QDebug>
#include <QSemaphore>
#include <QSemaphoreReleaser>
#include <QThread>

#include "WorkQueue.h"

class Consumer : public QThread
{
public:
    Consumer(WorkQueue &queue, QSemaphore &fileSlots)
        : m_queue(queue), m_fileSlots(fileSlots)
    {
    }

protected:
    void run() override
    {
        QString task;

        while (m_queue.getTask(task)) {
            QSemaphoreReleaser slot(m_fileSlots); // Limit concurrent analyses

            qDebug() << "Processing:" << task
                     << "| Thread:" << QThread::currentThreadId();
            QThread::msleep(20);
        }

        qDebug() << "Consumer exiting:" << QThread::currentThreadId();
    }

private:
    WorkQueue &m_queue;
    QSemaphore &m_fileSlots;
};

int main()
{
    WorkQueue queue;
    QSemaphore fileSlots(2); // Allow at most 2 simultaneous file analyses

    Consumer worker1(queue, fileSlots);
    Consumer worker2(queue, fileSlots);
    Consumer worker3(queue, fileSlots);

    worker1.start();
    worker2.start();
    worker3.start();

    for (int i = 1; i <= 10; ++i) {
        queue.addTask(QString("File_%1.txt").arg(i));
    }

    queue.stop(); // Drain-on-stop: existing tasks finish, then consumers exit

    worker1.wait();
    worker2.wait();
    worker3.wait();

    return 0;
}
