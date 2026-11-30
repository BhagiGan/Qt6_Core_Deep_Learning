#include <QApplication>
#include <QDebug>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Signals and Slots");

    auto *layout = new QVBoxLayout(&window);
    auto *label = new QLabel("Waiting...");
    auto *button = new QPushButton("Click Me");

    layout->addWidget(label);
    layout->addWidget(button);

    QObject::connect(button, &QPushButton::clicked, &window, [label]() {
        qDebug() << "Slot executed";
        label->setText("Button clicked!");
    });

    window.show();
    return app.exec();
}
