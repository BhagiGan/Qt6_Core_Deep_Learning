#include <QCoreApplication>
#include <QDebug>
#include <QList>
#include <QMap>
#include <QSet>
#include <QStringList>

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    QList<double> cpuHistory = {12.5, 18.4, 22.1, 45.7, 32.8};

    QMap<QString, double> metrics;
    metrics["CPU"] = 32.8;
    metrics["RAM"] = 76.4;
    metrics["Disk"] = 54.2;

    QStringList processes = {"Chrome", "Explorer", "Code", "Chrome"};
    QSet<QString> uniqueProcesses(processes.begin(), processes.end());

    QStringList warnings;
    if (metrics["RAM"] > 75.0) {
        warnings.append("High RAM usage");
    }
    if (metrics["CPU"] > 80.0) {
        warnings.append("High CPU usage");
    }

    qDebug() << "CPU History:" << cpuHistory;

    qDebug() << "\nMetrics:";
    for (auto it = metrics.cbegin(); it != metrics.cend(); ++it) {
        qDebug() << it.key() << ":" << it.value() << "%";
    }

    qDebug() << "\nUnique Processes:";
    for (const QString &process : uniqueProcesses) {
        qDebug() << process;
    }

    qDebug() << "\nWarnings:" << warnings;
    return 0;
}
