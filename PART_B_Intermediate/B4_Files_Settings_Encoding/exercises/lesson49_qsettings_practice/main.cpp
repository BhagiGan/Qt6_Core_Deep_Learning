#include <QCoreApplication>
#include <QDebug>
#include <QSettings>

// Practice: Persistent Preferences with QSettings (Lesson 49)
int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    QSettings settings("MyCompany", "SystemMonitorPractice");

    // TODO Step 1: Run once saving `theme = "dark"`, `refreshRate = 2000`, `showCPU = true`.
    // TODO Step 2: Comment out the writes, re-run, and confirm the values persisted!
    // TODO Step 3: Experiment with changing theme to "light", `settings.remove("theme")`,
    //              reading with a default fallback `"dark"`, and `settings.clear()`.

    return 0;
}
