#include <QApplication>
#include <QDebug>
#include <QObject>
#include <QPushButton>
#include <QWidget>

// Practice: QObject, Parent-Child Ownership & Meta-Object System (Lesson 33)
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // TODO Exercise A (Parent-child relationship):
    // Create a QWidget window and two child QPushButtons ("One", "Two") with `&window` as parent.
    // Print `window.children()` with qDebug().

    // TODO Exercise B (Object names & findChild):
    // Set object names "firstButton" and "secondButton", then find "secondButton"
    // using `window.findChild<QPushButton *>("secondButton")` and log it.

    // TODO Exercise C (Automatic destruction):
    // Inside an inner scope `{ ... }`, create a parent QObject and a child QObject,
    // connect the child's `&QObject::destroyed` signal to a qDebug() lambda,
    // and observe when the destroyed signal fires as the inner scope exits.

    return 0;
}
