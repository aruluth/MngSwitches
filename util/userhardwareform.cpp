#include "userhardwareform.h"
#include "ui_userhardwareform.h"

UserHardwareForm::UserHardwareForm(
    DBComms* db,
    QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UserHardwareForm)
    , db(db)
{
    ui->setupUi(this);

    lStreet = new StreetComboBox(this, db->getStreetList());

    ui->formLayout->insertRow(1, tr("Street"), lStreet);

    connect(lStreet, &QComboBox::currentTextChanged,
            this, &UserHardwareForm::setBuildingsCompleter);
    connect(ui->lHouseNo, &QComboBox::editTextChanged,
            this, [this]{emit addressChosen(address());});

    connect(lStreet, &QComboBox::currentIndexChanged,
            this, [this]{emit textChanged();});
    connect(ui->lHouseNo, &QComboBox::currentIndexChanged,
            this, [this]{emit textChanged();});
    connect(ui->lUserMAC, &QLineEdit::textChanged,
            this, [this]{emit textChanged();});
    connect(ui->lApartNo, &QLineEdit::textChanged,
            this, [this]{emit textChanged();});

    setTabOrder({ui->lUserMAC, lStreet, ui->lHouseNo, ui->lApartNo});
}

void UserHardwareForm::presetMac(const QString& mac)
{
    ui->lUserMAC->setText(mac);
    ui->lUserMAC->setEnabled(false);
}

void UserHardwareForm::presetAddr(const DBComms::PhysAddress& addr)
{
    ui->lHouseNo->setCurrentText(addr.buildingID);
    lStreet->setCurrentText(addr.street);
}

void UserHardwareForm::presetHw(const DBComms::UserHW & hw)
{
    presetAddr(hw.address);
    presetMac(hw.mac);
    ui->lApartNo->setText(QString::number(hw.apartNo));
}

void UserHardwareForm::clear()
{
    ui->lUserMAC->clear();
    ui->lApartNo->clear();
    ui->lHouseNo->clear();
    lStreet->clear();
    lStreet->addItems(db->getStreetList());
}

UserHardwareForm::~UserHardwareForm()
{
    delete ui;
}

QString UserHardwareForm::street() const
{
    return lStreet->currentText();
}

QString UserHardwareForm::house() const
{
    return ui->lHouseNo->currentText();
}

int UserHardwareForm::room() const
{
    return ui->lApartNo->text().toInt();
}

QString UserHardwareForm::mac() const
{
    return
        ui->lUserMAC->hasAcceptableInput() ?
        ui->lUserMAC->text() :
        "";
}

DBComms::PhysAddress UserHardwareForm::address() const
{
    return {street(), house()};
}

bool UserHardwareForm::isValid() const
{
    return ui->lUserMAC->hasAcceptableInput()
        && !ui->lHouseNo->currentText().isEmpty()
        && !ui->lApartNo->text().isEmpty()
        && !lStreet->currentText().isEmpty();
}

void UserHardwareForm::setBuildingsCompleter(const QString& street) {
    auto buildingList = db->getBuildingsForStreet(street);
    ui->lHouseNo->clear();
    ui->lHouseNo->addItems(buildingList);
}
