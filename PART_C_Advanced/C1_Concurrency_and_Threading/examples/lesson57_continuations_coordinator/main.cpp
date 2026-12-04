#include <QCoreApplication>
#include <QDebug>
#include <QFuture>
#include <QFutureWatcher>
#include <QStringList>
#include <QtConcurrent>
#include <stdexcept>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // 1. Continuation pipeline with then() and error handling via onFailed()
    auto pipelineFuture = QtConcurrent::run([]() -> QString {
        return QString("CPU:45;Memory:70");
    }).then([](const QString &raw) {
        return raw.split(';');
    }).then([](const QStringList &entries) {
        return QString("Pipeline report (%1 metrics)").arg(entries.size());
    }).onFailed([](const std::exception &e) {
        return QString("Pipeline error: %1").arg(e.what());
    });

    pipelineFuture.waitForFinished();
    qDebug() << pipelineFuture.result();

    // 2. Fan-in coordinator pattern for 3 independent metrics without blocking the event loop
    auto *cpuWatcher = new QFutureWatcher<int>(&app);
    auto *memWatcher = new QFutureWatcher<int>(&app);
    auto *diskWatcher = new QFutureWatcher<int>(&app);

    int completed = 0;
    auto checkAllDone = [&]() {
        ++completed;
        if (completed == 3) {
            qDebug() << "All metrics ready ->"
                     << "CPU:" << cpuWatcher->result() << "%"
                     << "| Memory:" << memWatcher->result() << "%"
                     << "| Disk:" << diskWatcher->result() << "%";
            app.quit();
        }
    };

    QObject::connect(cpuWatcher, &QFutureWatcher<int>::finished, &app, checkAllDone);
    QObject::connect(memWatcher, &QFutureWatcher<int>::finished, &app, checkAllDone);
    QObject::connect(diskWatcher, &QFutureWatcher<int>::finished, &app, checkAllDone);

    cpuWatcher->setFuture(QtConcurrent::run([]() { return 42; }));
    memWatcher->setFuture(QtConcurrent::run([]() { return 68; }));
    diskWatcher->setFuture(QtConcurrent::run([]() { return 55; }));

    return app.exec();
}
