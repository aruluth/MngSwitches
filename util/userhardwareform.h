#ifndef USERHARDWAREFORM_H
#define USERHARDWAREFORM_H

#include <QWidget>
#include "../dbcomms.h"
#include "streetcombobox.h"

namespace Ui {
class UserHardwareForm;
}

class UserHardwareForm : public QWidget
{
    Q_OBJECT

public:
    explicit UserHardwareForm(
        DBComms* db,
        QWidget *parent = nullptr);
    explicit UserHardwareForm(
        DBComms* db,
        QString mac,
        QWidget* parent);
    ~UserHardwareForm();

    QString street() const;
    QString house() const;
    int room() const;
    QString mac() const;
    DBComms::PhysAddress address() const;
    bool isValid() const;

    void presetMac(const QString& mac);
    void presetAddr(const DBComms::PhysAddress &);
    void presetHw(const DBComms::UserHW &);
    void clear();
private:
    StreetComboBox *lStreet;
    Ui::UserHardwareForm *ui;
    void setBuildingsCompleter(const QString& text);
    DBComms* db;

signals:
    void addressChosen(DBComms::PhysAddress);
    void textChanged();
};

#endif // USERHARDWAREFORM_H
