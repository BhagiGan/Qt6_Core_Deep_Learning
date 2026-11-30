#include <QCoreApplication>
#include <QDebug>
#include <QObject>
#include <QThread>
#include <QTimer>

// Practice: Direct vs Queued Connections (Lesson 35)
// Remember: Because this class uses Q_OBJECT, put it in a header or include "main.moc" at bottom.
class Emitter : public QObject {
    Q_OBJECT
public:
    void trigger() {
        qDebug() << "Before signal | thread:" << QThread::currentThread();
        emit pinged();
        qDebug() << "After signal";
    }
signals:
    void pinged();
};

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    Emitter emitter;
    QObject receiver;

    // TODO 1 & 2 (Direct vs Queued order):
    // Connect `&emitter, &Emitter::pinged` to `&receiver` with a lambda printing
    // `"Slot running"` and `QThread::currentThread()`.
    // First test `Qt::DirectConnection`, predict output order, then switch to `Qt::QueuedConnection`
    // and compare!

    // TODO 3 (Multiple receivers):
    // Connect a second receiver lambda to `&emitter, &Emitter::pinged` and verify both execute.

    QTimer::singleShot(0, &emitter, &Emitter::trigger);
    QTimer::singleShot(100, &app, &QCoreApplication::quit);
    return app.exec();
}

#include "main.moc"
