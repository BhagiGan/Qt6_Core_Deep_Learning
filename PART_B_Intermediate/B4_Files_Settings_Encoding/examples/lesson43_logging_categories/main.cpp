#include <QCoreApplication>
#include <QLoggingCategory>

Q_LOGGING_CATEGORY(logCpu, "app.cpu")
Q_LOGGING_CATEGORY(logMemory, "app.memory")

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    qCInfo(logCpu) << "CPU monitoring initialized";
    qCDebug(logCpu) << "Reading CPU usage";

    double cpuUsage = 45.7;
    qCInfo(logCpu) << "CPU usage:" << cpuUsage;

    double memoryUsage = 82.5;
    qCWarning(logMemory) << "Memory usage is high:" << memoryUsage;

    return 0;
}
