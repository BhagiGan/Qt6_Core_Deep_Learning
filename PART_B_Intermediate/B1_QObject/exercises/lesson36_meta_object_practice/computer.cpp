#include "computer.h"
#include <QDebug>

Computer::Computer(QObject *parent)
    : QObject(parent) {
}

// TODO 2-5: Implement `ram()`, `setRam(int value)` (emitting `ramChanged` only when value changes),
// and `restart()` printing "Computer restarting...".
