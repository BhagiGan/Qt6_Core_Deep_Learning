#ifndef CPUPLUGIN_H
#define CPUPLUGIN_H

#include <QObject>
#include "IMonitorPlugin.h"

class CpuPlugin : public QObject, public IMonitorPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID MonitorPlugin_iid)
    Q_INTERFACES(IMonitorPlugin)

public:
    QString name() const override;
    void startMonitoring() override;
};

#endif
