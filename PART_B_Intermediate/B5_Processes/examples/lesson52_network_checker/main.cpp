#include <QCoreApplication>
#include <QDebug>
#include <QProcess>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QProcess *process = new QProcess(&app);

    QObject::connect(process, &QProcess::readyReadStandardOutput, [process]() {
        QByteArray output = process->readAllStandardOutput();
        qDebug().noquote() << output;
    });

    QObject::connect(process, &QProcess::readyReadStandardError, [process]() {
        QByteArray error = process->readAllStandardError();
        qWarning().noquote() << error;
    });

    QObject::connect(process, &QProcess::finished,
                     [process](int exitCode, QProcess::ExitStatus status) {
        qDebug() << "-------------------";
        if (status == QProcess::NormalExit && exitCode == 0) {
            qDebug() << "Network check completed";
        } else {
            qDebug() << "Network check failed";
        }

        qDebug() << "Exit code:" << exitCode;

        process->deleteLater();
        QCoreApplication::quit();
    });

    QObject::connect(process, &QProcess::errorOccurred,
                     [](QProcess::ProcessError error) {
        qWarning() << "Process error:" << error;
    });

    qDebug() << "Starting network check...";
    process->start("ping", {"-n", "4", "google.com"});

    return app.exec();
}
