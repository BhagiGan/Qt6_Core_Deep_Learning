#include "SettingsManager.h"
#include <QSettings>

static QSettings createSettings() {
    return QSettings("MyCompany", "SystemMonitor");
}

QString SettingsManager::theme() {
    auto settings = createSettings();
    return settings.value("Appearance/theme", "dark").toString();
}

void SettingsManager::setTheme(const QString &value) {
    auto settings = createSettings();
    settings.setValue("Appearance/theme", value);
}

int SettingsManager::refreshRate() {
    auto settings = createSettings();
    return settings.value("Monitoring/refreshRate", 1000).toInt();
}

void SettingsManager::setRefreshRate(int value) {
    auto settings = createSettings();
    settings.setValue("Monitoring/refreshRate", value);
}

bool SettingsManager::showCPU() {
    auto settings = createSettings();
    return settings.value("Monitoring/showCPU", true).toBool();
}

void SettingsManager::setShowCPU(bool value) {
    auto settings = createSettings();
    settings.setValue("Monitoring/showCPU", value);
}
