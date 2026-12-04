#include <QCoreApplication>
#include <QDebug>
#include <QThread>

#include "FileScanner.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "Main (controller) thread:" << QThread::currentThread();

    auto *thread = new QThread(&app);
    auto *worker = new FileScanner(); // Parentless before moveToThread()

    worker->moveToThread(thread);

    QObject::connect(thread, &QThread::started,
                     worker, &FileScanner::scanFiles);

    // Queued delivery across threads because receiver (&app) lives on main thread
    QObject::connect(worker, &FileScanner::currentFileChanged,
                     &app, [](const QString &file) {
        qDebug() << "[Main thread]" << QThread::currentThread()
                 << "Current file:" << file;
    });

    QObject::connect(worker, &FileScanner::progressChanged,
                     &app, [](int percent) {
        qDebug() << "[Main thread] Progress:" << percent << "%";
    });

    QObject::connect(worker, &FileScanner::scanFinished,
                     thread, &QThread::quit);
    QObject::connect(thread, &QThread::finished,
                     worker, &QObject::deleteLater);
    QObject::connect(thread, &QThread::finished,
                     &app, &QCoreApplication::quit);

    thread->start();

    int code = app.exec();
    thread->wait();
    return code;
}
