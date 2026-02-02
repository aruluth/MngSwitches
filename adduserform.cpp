#include "adduserform.h"
#include "ui_adduserform.h"

#include <QCompleter>
#include <QLineEdit>
#include <QSqlQuery>

#include <QDebug>
AddUserForm::AddUserForm(

    QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AddUserForm)

{
    ui->setupUi(this);

    auto q = QSqlQuery("select * from Streets", QSqlDatabase::database());
    q.exec();
    QStringList streetList;
    while (q.next())
        streetList << q.value(0).toString();
    qDebug() << streetList;

    QCompleter* completer =
        new QCompleter(streetList, this);
    // completer->setCompletionMode(QCompleter::UnfilteredPopupCompletion);
    // completer->setModelSorting(QCompleter::CaseInsensitivelySortedModel);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    ui->lStreet->setCompleter(completer);
}

AddUserForm::~AddUserForm()
{
    delete ui;
}
