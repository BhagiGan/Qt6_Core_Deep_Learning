#include <QCoreApplication>
#include <QDebug>
#include <QMetaObject>
#include <QMetaProperty>
#include <QObject>
#include <QVariant>

class SystemMonitor : public QObject {
    Q_OBJECT
    Q_PROPERTY(double cpuUsage READ cpuUsage WRITE setCpuUsage NOTIFY cpuUsageChanged)
    Q_PROPERTY(double memoryUsage READ memoryUsage WRITE setMemoryUsage)
    Q_PROPERTY(bool monitoring READ isMonitoring)

public:
    explicit SystemMonitor(QObject *parent = nullptr)
        : QObject(parent) {
    }

    double cpuUsage() const {
        return m_cpuUsage;
    }

    void setCpuUsage(double value) {
        if (m_cpuUsage == value)
            return;
        m_cpuUsage = value;
        emit cpuUsageChanged();
    }

    double memoryUsage() const {
        return m_memoryUsage;
    }

    void setMemoryUsage(double value) {
        m_memoryUsage = value;
    }

    bool isMonitoring() const {
        return m_monitoring;
    }

signals:
    void cpuUsageChanged();

private:
    double m_cpuUsage = 35.5;
    double m_memoryUsage = 72.8;
    bool m_monitoring = true;
};

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    SystemMonitor monitor;
    const QMetaObject *meta = monitor.metaObject();

    qDebug() << "Class:" << meta->className();
    qDebug() << "\n--- Properties ---";

    for (int i = 0; i < meta->propertyCount(); ++i) {
        QMetaProperty property = meta->property(i);
        QVariant value = property.read(&monitor);

        qDebug() << "Name:" << property.name();
        qDebug() << "Type:" << property.typeName();
        qDebug() << "Value:" << value;
        qDebug() << "Writable:" << property.isWritable();
        qDebug() << "-------------------";
    }

    monitor.setProperty("cpuUsage", 65.2);
    qDebug() << "Updated CPU:" << monitor.property("cpuUsage");

    monitor.setProperty("status", "Healthy");
    qDebug() << "Dynamic property:" << monitor.property("status");

    return 0;
}

#include "main.moc"
