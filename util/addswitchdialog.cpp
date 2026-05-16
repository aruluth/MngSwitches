#include "addswitchdialog.h"
#include "switchmodellistmodel.h"
#include "ui_addswitchdialog.h"

AddSwitchDialog::AddSwitchDialog(DBComms *db, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddSwitchDialog)
{
    ui->setupUi(this);
    modComboBox = new QComboBox(this);
    modComboBox->setModel(new SwitchModelListModel(db, this));
    addrEditor = new AddrEditor(db, this);
    ui->formLayout->insertRow(0, tr("Model:"), modComboBox);
    ui->formLayout->insertRow(7, tr("Location:"), addrEditor);
    ui->lIp->setValidator(
        new QRegularExpressionValidator(
            QRegularExpression(
                "^(((?!25?[6-9])[12]\\d|[1-9])?\\d\\.?\\b){4}$"),
            ui->lIp));
    setTabOrder({modComboBox,
                 ui->lTitle,
                 ui->lDesc,
                 ui->lSerial,
                 ui->lMac,
                 ui->lIp,
                 addrEditor,
                 ui->buttonBox});
}

AddSwitchDialog::~AddSwitchDialog()
{
    delete ui;
}

void AddSwitchDialog::accept()
{
    if (auto sw = getSwitch();
        sw) {
        emit sendSwitch(sw);
        QDialog::accept();
    }
}

DBComms::SwitchPtr AddSwitchDialog::getSwitch()
{
    auto desc = ui->lDesc->text(),
        ip = ui->lIp->text(),
        mac = ui->lMac->text(),
        title = ui->lTitle->text(),
        serial = ui->lSerial->text();

    auto model =
        modComboBox->currentData(Qt::UserRole)
                     .value<DBComms::ModelPtr>();

    auto addr = addrEditor->getAddr();

    if (desc.isEmpty() ||
        !ui->lIp->hasAcceptableInput() ||
        !ui->lMac->hasAcceptableInput() ||
        title.isEmpty() ||
        serial.isEmpty() ||
        !addr.isValid())
        return {};

    return std::make_shared<DBComms::SwitchInfo>(
        model,
        0,
        title,
        serial,
        ip,
        mac,
        desc,
        addr
    );
}
