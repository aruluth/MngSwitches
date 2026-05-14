#include "userform.h"
#include "ui_userform.h"

#include <QMessageBox>

UserForm::UserForm(DBComms* db, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UserForm)
    , db(db)
{
    ui->setupUi(this);
    connect(ui->lIIN, &QLineEdit::editingFinished, this, &UserForm::iinSet);

    for (auto* i : {ui->lIIN,
                    ui->lName,
                    ui->lSurname,
                    ui->lPatronym})
        connect(i, &QLineEdit::textEdited,
                this, [this]{emit textChanged();});

    setTabOrder({ui->lSurname, ui->lName, ui->lPatronym, ui->lIIN});
}

UserForm::UserForm(DBComms *db, int uid, QWidget *parent)
{
    auto user = db->findUserByID(uid);
    setFieldsForUser(user);
}

UserForm::~UserForm()
{
    delete ui;
}

QString UserForm::iin() const
{
    return
        ui->lIIN->hasAcceptableInput() ?
        ui->lIIN->text().rightJustified(12, '0') :
        "";
}

QString UserForm::name() const
{
    return ui->lName->text();
}

QString UserForm::surname() const
{
    return ui->lSurname->text();
}

QString UserForm::patronym() const
{
    return ui->lPatronym->text();
}

bool UserForm::isValid() const
{
    return ui->lName->hasAcceptableInput()
        && !ui->lName->text().isEmpty()
        && ui->lSurname->hasAcceptableInput()
        && !ui->lSurname->text().isEmpty()
        && ui->lIIN->hasAcceptableInput();
}

DBComms::User UserForm::user() const
{
    return {surname(), name(), patronym(), iin()};
}

void UserForm::presetUserID(int uid)
{
    auto user = db->findUserByID(uid);
    setFieldsForUser(user);
}

void UserForm::clear()
{
    ui->lIIN->clear();
    ui->lName->clear();
    ui->lPatronym->clear();
    ui->lSurname->clear();
}

void UserForm::setFieldsForUser(std::optional<DBComms::User> &user) {
    ui->lName->setText(user->name);
    ui->lPatronym->setText(user->patronym);
    ui->lSurname->setText(user->surname);
    ui->lIIN->setText(user->iin);
}

void UserForm::iinSet() {
    auto user = db->findUserByIin(iin());
    if (!user)
        return;
    if (name().isEmpty()
        && surname().isEmpty()
        && patronym().isEmpty()) {
        setFieldsForUser(user);
        return;
    }

    if (name() == user->name
        && surname() == user->surname
        && patronym() == user->patronym)
        return;

    int msg =
        QMessageBox::question(
            this,
            tr("Differences in user data"),
            tr("There are different name/surname/patronym "
               "for the entered IIN. Which ones to keep? \n"
               " Yes: new,\n"
               " No: old"),
            QMessageBox::Yes | QMessageBox::No);

    if (msg == QMessageBox::No)
        setFieldsForUser(user);
}
