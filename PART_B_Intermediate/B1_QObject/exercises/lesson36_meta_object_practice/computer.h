#ifndef COMPUTER_H
#define COMPUTER_H

#include <QObject>

// Practice: Meta-Object System, Q_PROPERTY & Q_INVOKABLE (Lesson 36)
//
// TODO 1-5:
// - Add `Q_OBJECT` to enable meta-object features.
// - Add `Q_PROPERTY(int ram READ ram WRITE setRam NOTIFY ramChanged)` (start with READ only for Exercise 2,
//   then add WRITE for Exercise 3 and NOTIFY for Exercise 4).
// - Declare `int ram() const;` and `void setRam(int value);`.
// - Declare `Q_INVOKABLE void restart();`.
// - Declare `signals: void ramChanged(int newRam);`.
class Computer : public QObject {
    Q_OBJECT

public:
    explicit Computer(QObject *parent = nullptr);

private:
    int m_ram = 8;
};

#endif
