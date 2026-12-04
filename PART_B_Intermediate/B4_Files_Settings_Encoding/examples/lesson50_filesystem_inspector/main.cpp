#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QString logsPath = QDir::current().filePath("logs");

    // 1. Ensure logs directory exists
    QDir().mkpath(logsPath);

    // 2. Create sample log files if missing
    QStringList sampleFiles = {"system.log", "cpu.log", "network.log"};
    for (const QString &name : sampleFiles) {
        QString fullPath = QDir(logsPath).filePath(name);
        if (!QFile::exists(fullPath)) {
            QFile file(fullPath);
            if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream out(&file);
                out << "Sample entry for " << name << "\n";
            }
        }
    }

    // 3. Scan directory recursively and print file metadata
    qDebug() << "Scanning logs directory:" << logsPath;
    qint64 totalSize = 0;

    QDirIterator it(logsPath, {"*.log"}, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        QFileInfo info(it.next());
        qDebug() << "File:" << info.fileName()
                 << "| Size:" << info.size() << "bytes"
                 << "| Modified:" << info.lastModified().toString(Qt::ISODate);
        totalSize += info.size();
    }

    qDebug() << "Total log size:" << totalSize << "bytes";

    return 0;
}
