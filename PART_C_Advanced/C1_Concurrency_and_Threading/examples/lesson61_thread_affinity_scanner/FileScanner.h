#ifndef FILESCANNER_H
#define FILESCANNER_H

#include <QObject>
#include <QString>
#include <atomic>

class FileScanner : public QObject
{
    Q_OBJECT

public:
    explicit FileScanner(QObject *parent = nullptr);

    void requestStop();

public slots:
    void scanFiles();

signals:
    void progressChanged(int percentage);
    void currentFileChanged(const QString &file);
    void scanFinished();

private:
    std::atomic<bool> stopRequested{false};
};

#endif // FILESCANNER_H
