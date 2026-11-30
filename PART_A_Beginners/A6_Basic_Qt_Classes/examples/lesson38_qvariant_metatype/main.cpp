#include <QCoreApplication>
#include <QDebug>
#include <QMetaType>
#include <QString>
#include <QVariant>
#include <QVariantMap>

struct SensorReading {
    int sensorId;
    double temperature;
};

Q_DECLARE_METATYPE(SensorReading)

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    // 1. QVariant & QMetaType inspection
    QVariant value = 42;
    QMetaType type = value.metaType();
    qDebug() << "Type:" << type.name() << "Size:" << type.sizeOf() << "Valid:" << type.isValid();

    value = QString("100");
    bool ok = false;
    int parsed = value.toInt(&ok);
    qDebug() << "Parsed int:" << parsed << "ok:" << ok
             << "Stored type still:" << value.metaType().name();

    // 2. Custom type round-trip
    SensorReading reading{1, 36.5};
    QVariant wrapped = QVariant::fromValue(reading);
    SensorReading extracted = wrapped.value<SensorReading>();
    qDebug() << "Sensor ID:" << extracted.sensorId
             << "Temperature:" << extracted.temperature;

    // 3. Generic System Monitor map
    QVariantMap systemInfo;
    systemInfo["cpuUsage"] = 42.7;
    systemInfo["ramUsage"] = 68;
    systemInfo["connected"] = true;
    systemInfo["computerName"] = QString("DESKTOP");

    for (auto it = systemInfo.cbegin(); it != systemInfo.cend(); ++it) {
        qDebug() << it.key() << ":" << it.value();
    }

    return 0;
}
