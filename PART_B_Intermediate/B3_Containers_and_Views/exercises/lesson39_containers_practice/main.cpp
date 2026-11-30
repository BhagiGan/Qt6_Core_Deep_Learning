#include <QCoreApplication>
#include <QDebug>
#include <QList>
#include <QMap>
#include <QSet>
#include <QStringList>

// Practice: Qt Containers (Lesson 39)
//
// TODO 5 (Container design choices - answer in comments):
// 1. Store CPU history as decimal numbers:
// 2. Store process names with duplicates allowed:
// 3. Store unique process IDs:
// 4. Store metric names and their values:
// 5. Store metric names in sorted order:
// 6. Store heterogeneous values from a JSON response:

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    // TODO 1 (QList<int>):
    // Start with {10, 20, 30, 40, 50}, print all, append 60, remove 30,
    // change 40 to 400, and print final list -> expected: {10, 20, 400, 50, 60}.

    // TODO 2 (QStringList):
    // Create 5 software names, append one more, check contains("Chrome"),
    // find indexOf("VS Code"), and join with " | ".

    // TODO 3 (QMap<QString, double>):
    // Insert CPU=35.5, RAM=82.0, GPU=92.5; print RAM; update CPU=65.0; add Disk=40.0;
    // iterate to print all and find the highest metric.

    // TODO 4 (QSet<int>):
    // Given A={1,2,3,4,5} and B={4,5,6,7,8}, compute union, intersection, and A - B
    // (remember intersect() and subtract() mutate the receiver—copy first if needed!).

    return 0;
}
