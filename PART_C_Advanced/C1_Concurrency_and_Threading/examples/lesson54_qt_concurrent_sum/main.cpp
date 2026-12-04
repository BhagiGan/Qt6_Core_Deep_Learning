#include <QCoreApplication>
#include <QDebug>
#include <QFuture>
#include <QtConcurrent>

long long calculateSum()
{
    long long sum = 0;
    for (int i = 1; i <= 100000000; ++i) {
        sum += i;
    }
    return sum;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "Starting background calculation";

    QFuture<long long> future = QtConcurrent::run(calculateSum);

    qDebug() << "Calculation started";

    // Acceptable in a simple console demo; avoid blocking on the GUI thread.
    future.waitForFinished();

    qDebug() << "Result:" << future.result();

    return 0;
}
