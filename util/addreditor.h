#ifndef ADDREDITOR_H
#define ADDREDITOR_H

#include <QLineEdit>
#include <QWidget>
#include "../dbcomms.h"
#include "streetcombobox.h"

class AddrEditor : public QWidget {
    Q_OBJECT

public:
    AddrEditor(DBComms* db, QWidget* parent = nullptr);
    void setAddr(const DBComms::PhysAddress&);
    DBComms::PhysAddress getAddr() const;

private:
    StreetComboBox* street;
    QLineEdit* building;
    DBComms* db;
};

#endif // ADDREDITOR_H
