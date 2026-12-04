#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QTextStream>

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    // 1. Create a directory
    const QString folderPath = "SystemMonitorData";
    QDir dir;
    if (!dir.mkpath(folderPath)) {
        qDebug() << "Failed to create folder";
        return 1;
    }

    // 2. Create a report safely using QSaveFile
    const QString reportPath = folderPath + "/report.txt";
    QSaveFile reportFile(reportPath);
    if (!reportFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << reportFile.errorString();
        return 1;
    }

    QTextStream reportStream(&reportFile);
    reportStream << "System Monitor Report\n";
    reportStream << "--------------------\n";
    reportStream << "CPU Usage: 45.7%\n";
    reportStream << "RAM Usage: 72.3%\n";
    reportStream << "Generated: " << QDateTime::currentDateTime().toString() << '\n';

    if (!reportFile.commit()) {
        qDebug() << "Report save failed:" << reportFile.errorString();
        return 1;
    }

    // 3. Append a log entry
    const QString logPath = folderPath + "/monitor.log";
    QFile logFile(logPath);
    if (!logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        qDebug() << logFile.errorString();
        return 1;
    }

    QTextStream logStream(&logFile);
    logStream << QDateTime::currentDateTime().toString() << " - Report generated\n";
    logFile.close();

    // 4. Read the report line by line
    QFile readFile(reportPath);
    if (!readFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << readFile.errorString();
        return 1;
    }

    QTextStream readStream(&readFile);
    qDebug() << "\n--- Report Contents ---";
    while (!readStream.atEnd()) {
        qDebug().noquote() << readStream.readLine();
    }
    readFile.close();

    // 5. Inspect file metadata
    QFileInfo info(reportPath);
    qDebug() << "\n--- File Information ---";
    qDebug() << "Exists:" << info.exists();
    qDebug() << "Size:" << info.size() << "bytes";
    qDebug() << "Modified:" << info.lastModified();

    return 0;
}
