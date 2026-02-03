#include "adduserform.h"
#include "ui_adduserform.h"

#include <QCompleter>
#include <QLineEdit>
#include <QSqlQuery>

#include <QDebug>
AddUserForm::AddUserForm(
    DBComms* db,
    QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AddUserForm)
    , db(db)
{
    ui->setupUi(this);
    QStringList streetList = db->getStreetList();
    auto completer = new QCompleter(std::move(streetList), this);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    ui->lStreet->setCompleter(completer);

    connect(ui->lStreet, &QLineEdit::editingFinished,
            this, &AddUserForm::setBuildingsCompleter);
    connect(ui->lHouseNo, &QLineEdit::editingFinished,
            this, &AddUserForm::setSwitchesCompleter);
}

AddUserForm::~AddUserForm()
{
    delete ui;
}

void AddUserForm::setBuildingsCompleter() {
    auto buildingsList = db->getBuildingsForStreet(
        ui->lStreet->text());

    auto completer = new QCompleter(std::move(buildingsList), this);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    ui->lHouseNo->setCompleter(completer);
}

void AddUserForm::setSwitchesCompleter() {
    auto switchesList =
        db->getSwitchesAt({ui->lStreet->text(), ui->lHouseNo->text()})
            | std::ranges::views::transform(
                [&](auto& a){
                                return std::format("");});
    // auto completer = new QCompleter(std::move())
}
