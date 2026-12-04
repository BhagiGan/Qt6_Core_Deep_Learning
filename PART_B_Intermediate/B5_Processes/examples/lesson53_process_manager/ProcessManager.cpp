#include "ProcessManager.h"

ProcessManager::ProcessManager(QObject *parent)
    : QObject(parent),
      process(new QProcess(this))
{
    connect(process, &QProcess::readyReadStandardOutput, this, [this]() {
        QString output = QString::fromLocal8Bit(process->readAllStandardOutput());
        emit outputReceived(output);
    });

    connect(process, &QProcess::readyReadStandardError, this, [this]() {
        QString error = QString::fromLocal8Bit(process->readAllStandardError());
        emit processError(error);
    });

    connect(process, &QProcess::finished,
            this, [this](int exitCode, QProcess::ExitStatus status) {
        Q_UNUSED(status);
        emit processFinished(exitCode);
    });

    connect(process, &QProcess::errorOccurred,
            this, [this](QProcess::ProcessError error) {
        Q_UNUSED(error);
        emit processError(process->errorString());
    });
}

void ProcessManager::runNetworkCheck()
{
    if (process->state() != QProcess::NotRunning) {
        emit processError("A process is already running");
        return;
    }

    process->start("ping", {"-n", "4", "google.com"});
}
