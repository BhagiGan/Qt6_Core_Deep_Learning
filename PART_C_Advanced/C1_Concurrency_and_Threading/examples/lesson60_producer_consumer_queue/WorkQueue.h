#ifndef WORKQUEUE_H
#define WORKQUEUE_H

#include <QMutex>
#include <QQueue>
#include <QString>
#include <QWaitCondition>

class WorkQueue
{
public:
    void addTask(const QString &task);
    bool getTask(QString &task);
    void stop();

private:
    QQueue<QString> tasks;
    QMutex mutex;
    QWaitCondition condition;
    bool stopped = false;
};

#endif // WORKQUEUE_H
