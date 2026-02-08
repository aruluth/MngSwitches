#ifndef SWITCHCONNECTIONSTABLE_H
#define SWITCHCONNECTIONSTABLE_H

#include <QObject>
#include <QWidget>
#include <QTableWidget>

class SwitchConnectionsTable : public QTableWidget
{
    Q_OBJECT
public:
    explicit SwitchConnectionsTable(int switchModelID, QWidget *parent = nullptr);

signals:
};

#endif // SWITCHCONNECTIONSTABLE_H
