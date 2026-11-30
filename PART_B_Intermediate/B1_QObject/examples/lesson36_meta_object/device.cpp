#include "device.h"
#include <QDebug>

Device::Device(QObject *parent)
    : QObject(parent) {
}

double Device::temperature() const {
    return m_temperature;
}

void Device::setTemperature(double value) {
    if (m_temperature == value)
        return;

    m_temperature = value;
    emit temperatureChanged(m_temperature);
}

void Device::resetDevice() {
    qDebug() << "Device reset";
}
