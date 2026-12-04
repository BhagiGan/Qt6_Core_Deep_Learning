#include <QCoreApplication>
#include <QDebug>
#include <QFuture>
#include <QFutureSynchronizer>
#include <QFutureWatcher>
#include <QList>
#include <QPromise>
#include <QStringList>
#include <QtConcurrent>

int calculateCpuUsage() { return 45; }
int calculateMemoryUsage() { return 70; }
int analyzeLogs() { return 120; }

int square(int number) { return number * number; }
int isError(const QString &line) { return line.contains("ERROR") ? 1 : 0; }
void addCount(int &total, int value) { total += value; }

void calculateWithProgress(QPromise<int> &promise)
{
    promise.setProgressRange(0, 100);
    int result = 0;

    for (int i = 0; i < 100; ++i) {
        result += i;
        promise.setProgressValue(i + 1);
    }

    promise.addResult(result);
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // 1. Multiple independent tasks with QFutureSynchronizer (console demo)
    QFutureSynchronizer<int> synchronizer;
    synchronizer.addFuture(QtConcurrent::run(calculateCpuUsage));
    synchronizer.addFuture(QtConcurrent::run(calculateMemoryUsage));
    synchronizer.addFuture(QtConcurrent::run(analyzeLogs));
    synchronizer.waitForFinished();

    qDebug() << "Synchronizer completed" << synchronizer.futures().size() << "tasks";

    // 2. QtConcurrent::mapped()
    QList<int> numbers = {1, 2, 3, 4, 5};
    QFuture<int> mappedFuture = QtConcurrent::mapped(numbers, square);
    mappedFuture.waitForFinished();
    qDebug() << "Squares:" << mappedFuture.results();

    // 3. QtConcurrent::mappedReduced()
    QStringList logs = {
        "INFO: Started",
        "ERROR: File missing",
        "WARNING: Low memory",
        "ERROR: Connection failed",
        "INFO: Completed"
    };
    QFuture<int> reducedFuture = QtConcurrent::mappedReduced<int>(logs, isError, addCount);
    reducedFuture.waitForFinished();
    qDebug() << "Errors:" << reducedFuture.result();

    // 4. QPromise + QFutureWatcher progress demo (event-driven)
    auto *watcher = new QFutureWatcher<int>(&app);
    QObject::connect(watcher, &QFutureWatcher<int>::progressValueChanged,
                     [](int value) {
        if (value % 25 == 0) {
            qDebug() << "Promise progress:" << value << "%";
        }
    });
    QObject::connect(watcher, &QFutureWatcher<int>::finished,
                     [&app, watcher]() {
        qDebug() << "Promise result:" << watcher->result();
        app.quit();
    });

    watcher->setFuture(QtConcurrent::run(calculateWithProgress));

    return app.exec();
}
