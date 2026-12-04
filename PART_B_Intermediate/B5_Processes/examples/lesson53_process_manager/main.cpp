#include <QCoreApplication>
#include <QDebug>

#include "ProcessManager.h"

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    ProcessManager manager;

    QObject::connect(&manager, &ProcessManager::outputReceived,
                     [](const QString &text) {
        qDebug().noquote() << text;
    });

    QObject::connect(&manager, &ProcessManager::processFinished,
                     [&app](int exitCode) {
        qDebug() << "Finished with code:" << exitCode;
        app.quit();
    });

    QObject::connect(&manager, &ProcessManager::processError,
                     [](const QString &error) {
        qWarning() << error;
    });

    manager.runNetworkCheck();

    return app.exec();
}
