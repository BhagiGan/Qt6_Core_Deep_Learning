#ifndef DEVICE_H
#define DEVICE_H

#include <QObject>

class Device : public QObject {
    Q_OBJECT
    Q_PROPERTY(double temperature READ temperature WRITE setTemperature NOTIFY temperatureChanged)

public:
    explicit Device(QObject *parent = nullptr);

    double temperature() const;
    void setTemperature(double value);

    Q_INVOKABLE void resetDevice();

signals:
    void temperatureChanged(double value);

private:
    double m_temperature = 25.0;
};

#endif
