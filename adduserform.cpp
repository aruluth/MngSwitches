#include "adduserform.h"
#include "ui_adduserform.h"

#include <QCompleter>
#include <QKeyEvent>
#include <QLineEdit>
#include <QSqlQuery>
#include <QStandardItemModel>
#include <QStringTokenizer>

#include <QDebug>
#include <QObject>

#include "util/userform.h"
#include "util/userhardwareform.h"

AddUserForm::AddUserForm(DBComms *db, SwitchesListModel *swlm, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AddUserForm)
    , db(db)
{
    ui->setupUi(this);

    fHardware = new UserHardwareForm(db, this);
    fUser = new UserForm(db, this);
    switchBox = new SwitchComboBox(swlm, false, this);

    ui->horizontalLayout_2->insertWidget(0, fUser);
    ui->horizontalLayout_2->insertWidget(1, fHardware);
    ui->ConnectionForm->insertRow(
        0,
        tr("Switch:"),
        switchBox);

    connect(fHardware,
            &UserHardwareForm::addressChosen,
            switchBox,
            &SwitchComboBox::setAddrToLookUp);


    // QStringList streetList = db->getStreetList();

    connect(switchBox, &SwitchComboBox::switchSelected,
            this, &AddUserForm::setPortsCompleter);
    connect(ui->pushButton, &QPushButton::clicked,
            this, &AddUserForm::saveUserInfo);

    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    setTabOrder({fUser,
                 fHardware,
                 switchBox,
                 ui->cPort,
                 ui->pushButton});
}

AddUserForm::~AddUserForm()
{
    delete ui;
}

void AddUserForm::setPortsCompleter(DBComms::SwitchPtr sw) {
    ui->cPort->clear();
    auto* model = qobject_cast<QStandardItemModel*>
        (ui->cPort->model());
    for (auto& [i, v] : db->getPortsForSwitch(sw)) {
        int t = ui->cPort->count();
        ui->cPort->addItem(i);
        model->item(t)->setEnabled(!v);
        if (v & DBComms::Uplink)
            model->item(t)->setForeground(Qt::green);
        if (v & DBComms::Broken)
            model->item(t)->setForeground(Qt::red);
    }
}

void AddUserForm::saveUserInfo() {

    auto sw = switchBox->currentSwitch();
    const auto& port = ui->cPort->currentText();

    if (!fUser->isValid()
        || !fHardware->isValid()
        || !sw
        || !port.isEmpty()) {
        ui->pushButton->setText("mistaek");
        return;
    }

    auto user = fUser->user();
    DBComms::UserHW uRouter{
        user.name + " apt " + QString::number(fHardware->room()),
        fHardware->mac(),
        fHardware->address(),
        fHardware->room()
    };

    int uid = db->addUser(user);
    bool res = db->addUserHw(uid, uRouter);
    res &= db->connectUserToComm(uRouter.mac, sw->title, port);
    ui->pushButton->setText(res ? "saved" : "error");
}
