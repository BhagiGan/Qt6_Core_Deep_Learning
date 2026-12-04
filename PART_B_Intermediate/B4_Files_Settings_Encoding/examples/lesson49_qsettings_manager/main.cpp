#include <QCoreApplication>
#include <QDebug>
#include "SettingsManager.h"

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    SettingsManager::setTheme("dark");
    SettingsManager::setRefreshRate(500);
    SettingsManager::setShowCPU(true);

    qDebug() << "Theme:" << SettingsManager::theme();
    qDebug() << "Refresh rate:" << SettingsManager::refreshRate();
    qDebug() << "Show CPU:" << SettingsManager::showCPU();

    return 0;
}
