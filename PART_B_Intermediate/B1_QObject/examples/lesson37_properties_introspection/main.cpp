#include <QCoreApplication>
#include <QDebug>
#include <QMetaObject>
#include <QMetaProperty>
#include <QObject>

class Device : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString model READ model CONSTANT)
    Q_PROPERTY(int battery READ battery WRITE setBattery NOTIFY batteryChanged)

public:
    explicit Device(QObject *parent = nullptr)
        : QObject(parent) {
    }

    QString model() const {
        return "Laptop";
    }

    int battery() const {
        return m_battery;
    }

    void setBattery(int value) {
        if (value < 0 || value > 100)
            return;
        if (m_battery == value)
            return;

        m_battery = value;
        emit batteryChanged(m_battery);
    }

signals:
    void batteryChanged(int value);

private:
    int m_battery = 100;
};

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    Device device;
    const QMetaObject *meta = device.metaObject();

    qDebug() << "Class:" << meta->className();
    for (int i = meta->propertyOffset(); i < meta->propertyCount(); ++i) {
        QMetaProperty property = meta->property(i);
        qDebug() << "Property:" << property.name()
                 << "Type:" << property.typeName()
                 << "Value:" << property.read(&device);
    }

    return 0;
}

#include "main.moc"
