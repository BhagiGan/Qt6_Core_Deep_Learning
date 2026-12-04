#ifndef PROCESSMANAGER_H
#define PROCESSMANAGER_H

#include <QObject>
#include <QProcess>

class ProcessManager : public QObject
{
    Q_OBJECT

public:
    explicit ProcessManager(QObject *parent = nullptr);

    void runNetworkCheck();

signals:
    void outputReceived(const QString &text);
    void processFinished(int exitCode);
    void processError(const QString &error);

private:
    QProcess *process;
};

#endif // PROCESSMANAGER_H
