#include <QCoreApplication>
#include <QDebug>
#include <QList>
#include <QString>
#include <QTimer>

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    const QString toolName = "Qt Core Toolkit";
    QList<int> readings{18, 21, 19, 24};

    qInfo() << toolName << "readings:" << readings;

    QTimer::singleShot(500, &app, [&app]() {
        qInfo() << "Timer fired; exiting event loop.";
        app.quit();
    });

    return app.exec();
}
