#ifndef IMONITORPLUGIN_H
#define IMONITORPLUGIN_H

#include <QString>
#include <QtPlugin>

class IMonitorPlugin {
public:
    virtual ~IMonitorPlugin() = default;

    virtual QString name() const = 0;
    virtual void startMonitoring() = 0;
};

#define MonitorPlugin_iid "com.example.MonitorPlugin/1.0"
Q_DECLARE_INTERFACE(IMonitorPlugin, MonitorPlugin_iid)

#endif
