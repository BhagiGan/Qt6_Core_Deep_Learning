#include "CpuPlugin.h"
#include <QDebug>

QString CpuPlugin::name() const {
    return "CPU Monitor";
}

void CpuPlugin::startMonitoring() {
    qDebug() << "CPU monitoring started";
}
