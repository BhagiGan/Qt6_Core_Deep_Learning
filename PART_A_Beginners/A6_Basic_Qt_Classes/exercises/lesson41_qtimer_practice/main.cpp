#include <QApplication>
#include <QDebug>
#include <QLabel>
#include <QPushButton>
#include <QTime>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

// Practice: QTimer & Event Processing (Lesson 41)
//
// TODO 1 (Digital clock):
// Display the current time updated every 1000 ms, with Start and Stop buttons
// wired to `timer->start(1000)` and `timer->stop()`.
//
// TODO 2 (Countdown timer):
// Build a 10 -> 1 countdown using QTimer, printing "Time's up!" and stopping at 0.
//
// TODO 3 (Extended System Monitor):
// Extend the lesson example with simulated RAM & Disk labels, a 2-second interval,
// and Start / Stop Monitoring buttons.
//
// TODO 4 (Reflection - answer in a comment):
// If a timer fires every 1 second, but its connected slot takes 5 seconds to complete,
// what happens to the GUI and why?

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("QTimer Practice");
    window.resize(320, 180);

    // Build Exercise 1 (or swap in Exercises 2-3) here.

    window.show();
    return app.exec();
}
