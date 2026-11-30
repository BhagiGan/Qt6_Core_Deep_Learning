#include <QCoreApplication>
#include <QDebug>
#include <QPluginLoader>

#include "IMonitorPlugin.h"

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    QPluginLoader loader("plugins/CpuPlugin.dll");
    QObject *pluginObject = loader.instance();

    if (pluginObject == nullptr) {
        qDebug() << loader.errorString();
        return 1;
    }

    auto *plugin = qobject_cast<IMonitorPlugin *>(pluginObject);
    if (plugin) {
        qDebug() << plugin->name();
        plugin->startMonitoring();
    }

    return 0;
}
