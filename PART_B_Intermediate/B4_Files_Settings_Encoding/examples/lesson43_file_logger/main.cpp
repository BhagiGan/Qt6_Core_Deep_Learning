#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QFile>
#include <QMessageLogContext>
#include <QTextStream>

void myMessageHandler(QtMsgType type,
                      const QMessageLogContext &context,
                      const QString &message) {
    QFile file("application.log");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        return;
    }

    QTextStream out(&file);
    QString level;

    switch (type) {
    case QtDebugMsg:
        level = "DEBUG";
        break;
    case QtInfoMsg:
        level = "INFO";
        break;
    case QtWarningMsg:
        level = "WARNING";
        break;
    case QtCriticalMsg:
        level = "CRITICAL";
        break;
    case QtFatalMsg:
        level = "FATAL";
        break;
    }

    const QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    out << timestamp << " [" << level << "] " << message;

    if (context.file) {
        out << " | File: " << context.file;
    }
    if (context.line) {
        out << " | Line: " << context.line;
    }
    out << Qt::endl;
}

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    qInstallMessageHandler(myMessageHandler);

    qInfo() << "Application started";
    qDebug() << "Debugging application";
    qWarning() << "Configuration file missing";
    qCritical() << "Monitoring service unavailable";

    return 0;
}
