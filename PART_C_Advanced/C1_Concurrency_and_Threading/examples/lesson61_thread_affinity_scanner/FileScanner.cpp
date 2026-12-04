#include "FileScanner.h"

#include <QDebug>
#include <QDir>
#include <QThread>

FileScanner::FileScanner(QObject *parent)
    : QObject(parent)
{
}

void FileScanner::requestStop()
{
    stopRequested.store(true);
}

void FileScanner::scanFiles()
{
    qDebug() << "FileScanner running on thread:" << QThread::currentThread();

    QDir directory(QDir::currentPath());
    QStringList files = directory.entryList(QDir::Files);

    const int total = files.size();
    for (int i = 0; i < total; ++i) {
        if (stopRequested.load()) {
            qDebug() << "Scan cancelled cooperatively.";
            break;
        }

        emit currentFileChanged(files[i]);
        int percentage = (i + 1) * 100 / total;
        emit progressChanged(percentage);

        QThread::msleep(30); // Simulated work for demonstration
    }

    emit scanFinished();
}
