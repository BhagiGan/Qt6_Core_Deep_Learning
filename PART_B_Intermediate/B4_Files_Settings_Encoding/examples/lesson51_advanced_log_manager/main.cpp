#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QString logsPath = QDir::current().filePath("SystemMonitor/logs");

    if (!QDir().mkpath(logsPath)) {
        qWarning() << "Could not create logs directory";
        return 1;
    }

    QDirIterator it(logsPath, {"*.log"}, QDir::Files, QDirIterator::Subdirectories);

    const qint64 largeFileLimit = 5LL * 1024 * 1024;

    while (it.hasNext()) {
        QFileInfo info(it.next());

        qDebug() << "\n----------------------";
        qDebug() << "Name:" << info.fileName();
        qDebug() << "Path:" << info.absoluteFilePath();
        qDebug() << "Size:" << info.size() << "bytes";
        qDebug() << "Modified:" << info.lastModified().toString();

        if (info.size() > largeFileLimit) {
            qDebug() << "WARNING: Large log file";
        }
    }

    return 0;
}
