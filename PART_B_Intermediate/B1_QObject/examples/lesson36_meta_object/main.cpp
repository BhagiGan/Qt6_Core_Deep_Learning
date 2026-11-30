#include <QCoreApplication>
#include <QDebug>
#include <QMetaObject>
#include <QVariant>
#include "device.h"

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    Device device;

    qDebug() << "Class name:" << device.metaObject()->className();
    qDebug() << "C++ getter:" << device.temperature();
    qDebug() << "Qt property:" << device.property("temperature").toDouble();

    QObject::connect(&device, &Device::temperatureChanged, [](double value) {
        qDebug() << "Temperature changed:" << value;
    });

    device.setProperty("temperature", 75.0);
    QMetaObject::invokeMethod(&device, "resetDevice");

    return 0;
}
