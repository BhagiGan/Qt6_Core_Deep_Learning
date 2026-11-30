#ifndef CLICKMONITOR_H
#define CLICKMONITOR_H

#include <QEvent>
#include <QObject>

class ClickMonitor : public QObject {
    Q_OBJECT

public:
    explicit ClickMonitor(QObject *parent = nullptr);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif
