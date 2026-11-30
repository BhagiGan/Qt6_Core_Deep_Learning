#include <QCoreApplication>
#include <QDebug>
#include <QObject>

// Practice: Qt Properties Deep Dive (Lesson 37)
class DisplayDevice : public QObject {
    Q_OBJECT

    // TODO Exercise A (Read-only property):
    // Add `serialNumber` with READ only (no WRITE, no NOTIFY) returning a fixed serial string.

    // TODO Exercise B (Writable property):
    // Add `brightness` with READ, WRITE, NOTIFY accepting 0..100 and emitting only on change.

public:
    explicit DisplayDevice(QObject *parent = nullptr)
        : QObject(parent) {
    }
};

// TODO Exercise D (Design decision - answer in comments):
// Choose read-only, writable, CONSTANT, or dynamic for each and explain why:
// 1. Application version:
// 2. CPU usage:
// 3. User-selected theme:
// 4. Device model:

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    DisplayDevice device;

    // TODO A & B: Test reading serialNumber and setting/observing brightness via Qt properties.

    // TODO C (Dynamic property):
    // Attach `device.setProperty("connected", true);` at runtime without changing DisplayDevice,
    // then read it back with `device.property("connected")`.

    return 0;
}

#include "main.moc"
