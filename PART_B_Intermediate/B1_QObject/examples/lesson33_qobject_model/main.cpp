#include <QApplication>
#include <QDebug>
#include <QPushButton>
#include <QWidget>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("QObject Example");
    window.resize(400, 200);

    QPushButton *button = new QPushButton("Click Me", &window);
    button->setObjectName("myButton");
    button->setGeometry(100, 70, 150, 40);

    qDebug() << "Button name:" << button->objectName();
    qDebug() << "Button class:" << button->metaObject()->className();

    window.show();
    return app.exec();
}
