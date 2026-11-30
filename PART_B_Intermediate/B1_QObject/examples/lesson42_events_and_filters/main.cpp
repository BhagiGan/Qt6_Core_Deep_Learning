#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include "ClickMonitor.h"
#include "ClickableWidget.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    ClickableWidget window;
    window.setWindowTitle("Lesson 42: Events & Event Filters");

    auto *layout = new QVBoxLayout(&window);
    auto *button = new QPushButton("Save", &window);
    button->setObjectName("saveButton");
    layout->addWidget(button);

    auto *monitor = new ClickMonitor(&window);
    button->installEventFilter(monitor);

    window.show();
    return app.exec();
}
