#include "WorkQueue.h"

#include <QMutexLocker>

void WorkQueue::addTask(const QString &task)
{
    {
        QMutexLocker locker(&mutex);

        if (stopped) {
            return;
        }

        tasks.enqueue(task);
    }

    condition.wakeOne();
}

bool WorkQueue::getTask(QString &task)
{
    QMutexLocker locker(&mutex);

    while (tasks.isEmpty() && !stopped) {
        condition.wait(&mutex);
    }

    if (tasks.isEmpty()) {
        return false;
    }

    task = tasks.dequeue();
    return true;
}

void WorkQueue::stop()
{
    {
        QMutexLocker locker(&mutex);
        stopped = true;
    }

    condition.wakeAll();
}
