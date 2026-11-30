#include <QCoreApplication>
#include <QDebug>
#include <QMetaType>
#include <QString>
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>

// Practice: QVariant & QMetaType (Lesson 38)
//
// TODO 5 (Custom type):
// Define `struct Employee { QString name; int age; };` and declare it with Q_DECLARE_METATYPE.

// TODO 6 (Architecture reflection - answer in comments):
// For a plugin-based monitoring app (CPU plugin, network plugin, disk plugin),
// when would you choose `double`, `QVariant`, or `QVariantMap`?

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    // TODO 1 (Basic QVariant):
    // Store 500, print value & metaType().name(), convert to double,
    // assign QString("Qt Learning"), and print the new type name.

    // TODO 2 (Conversion validation):
    // Try toInt(&ok) on QVariant(QString("1234")) and QVariant(QString("Hello")).

    // TODO 3 (QVariantList):
    // Store 25, 45.5, true, QString("Connected") and print each via its converter.

    // TODO 4 (QVariantMap):
    // Store name="MyPC", cpu=65.5, ram=16, isOnline=true and retrieve each by key.

    // TODO 5 (Test custom type):
    // Wrap an Employee via QVariant::fromValue() and extract with .value<Employee>().

    return 0;
}
