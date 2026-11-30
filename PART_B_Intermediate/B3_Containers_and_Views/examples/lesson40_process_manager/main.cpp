#include <QCoreApplication>
#include <QDebug>
#include <QList>
#include <QString>
#include <algorithm>

struct Process {
    QString name;
    double cpuUsage;
    double memoryUsage;
};

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    QList<Process> processes = {
        {"Chrome", 45.2, 1200.0},
        {"Explorer", 5.4, 300.0},
        {"Code", 30.1, 900.0},
        {"Game", 85.0, 4500.0},
        {"Notepad", 1.2, 100.0}
    };

    // Step 1: Sort by CPU usage, highest first.
    std::sort(processes.begin(), processes.end(),
              [](const Process &a, const Process &b) {
                  return a.cpuUsage > b.cpuUsage;
              });

    // Step 2: Display high-CPU processes without mutating `processes`.
    qDebug() << "High CPU processes:";
    for (const Process &process : processes) {
        if (process.cpuUsage > 40.0) {
            qDebug() << process.name << process.cpuUsage;
        }
    }

    // Step 3: Remove processes using more than 4000 MB of memory.
    processes.removeIf([](const Process &process) {
        return process.memoryUsage > 4000.0;
    });

    // Step 4: Display remaining processes.
    qDebug() << "\nRemaining processes:";
    for (const Process &process : processes) {
        qDebug() << process.name << process.cpuUsage << process.memoryUsage;
    }

    return 0;
}
