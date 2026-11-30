#include "ClickMonitor.h"
#include <QDebug>

ClickMonitor::ClickMonitor(QObject *parent)
    : QObject(parent) {
}

bool ClickMonitor::eventFilter(QObject *watched, QEvent *event) {
    if (event->type() == QEvent::MouseButtonPress) {
        qDebug() << "Event filter observed MouseButtonPress on:" << watched->objectName();
    }
    return false; // Let the target widget continue processing the click normally.
}
