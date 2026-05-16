#ifndef USERFORM_H
#define USERFORM_H

#include <QLineEdit>
// #include <QWidget>
#include "../dbcomms.h"

namespace Ui {
class UserForm;
}

class UserForm : public QWidget
{
    Q_OBJECT

public:
    explicit UserForm(DBComms* db, QWidget *parent = nullptr);
    explicit UserForm(DBComms* db, int uid, QWidget* parent = nullptr);
    ~UserForm();
    QString iin() const;
    QString name() const;
    QString surname() const;
    QString patronym() const;
    bool isValid() const;

    DBComms::User user() const;
    void presetUserID(int);
    void clear();
private:
    Ui::UserForm *ui;
    DBComms* db;

private slots:
    void setFieldsForUser(std::optional<DBComms::User> &user);
    void iinSet();

signals:
    void textChanged();
};

#endif // USERFORM_H
