#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QString>

class SettingsManager {
public:
    static QString theme();
    static void setTheme(const QString &value);

    static int refreshRate();
    static void setRefreshRate(int value);

    static bool showCPU();
    static void setShowCPU(bool value);
};

#endif
