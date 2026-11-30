#include "ClickableWidget.h"
#include <QDebug>

ClickableWidget::ClickableWidget(QWidget *parent)
    : QWidget(parent) {
    setMinimumSize(320, 200);
    setFocusPolicy(Qt::StrongFocus);
}

void ClickableWidget::mousePressEvent(QMouseEvent *event) {
    qDebug() << "Mouse clicked! Local:" << event->position()
             << "Global:" << event->globalPosition();
    QWidget::mousePressEvent(event);
}

void ClickableWidget::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        qDebug() << "Escape pressed";
    } else if (event->key() == Qt::Key_S && event->modifiers() == Qt::ControlModifier) {
        qDebug() << "Ctrl + S pressed";
    } else {
        qDebug() << "Key pressed:" << event->text();
    }
    QWidget::keyPressEvent(event);
}

void ClickableWidget::resizeEvent(QResizeEvent *event) {
    qDebug() << "Resized from" << event->oldSize() << "to" << event->size();
    QWidget::resizeEvent(event);
}

void ClickableWidget::closeEvent(QCloseEvent *event) {
    qDebug() << "Window closing";
    event->accept();
}
