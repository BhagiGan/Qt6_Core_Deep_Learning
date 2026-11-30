#include <QCoreApplication>
#include <QDebug>
#include <QMetaObject>
#include <QVariant>
#include "computer.h"

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    Computer computer;

    // TODO 1: Print `computer.metaObject()->className()`.

    // TODO 2: Read `computer.property("ram")`.

    // TODO 4: Connect `&computer, &Computer::ramChanged` to a lambda printing the new RAM value.

    // TODO 3: Update RAM with `computer.setProperty("ram", 16)` and verify the value changed.

    // TODO 5: Invoke `restart` dynamically with `QMetaObject::invokeMethod(&computer, "restart")`.

    return 0;
}
