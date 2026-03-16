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

CustomCBox::CustomCBox(QWidget* parent, QStringList completions)
    : QComboBox(parent) {
    addItems(completions);
    setEditable(true);
    completer()->setFilterMode(Qt::MatchContains);
    completer()->setCaseSensitivity(Qt::CaseInsensitive);
}

void CustomCBox::keyPressEvent(QKeyEvent* e) {
    const auto& completion = completer()->currentCompletion();
    if (completion.size() > 0) {
        if (e->key() == Qt::Key_Tab || e->key() == Qt::Key_Right)
            setCurrentIndex(findText(completion));
    }
    QComboBox::keyPressEvent(e);
}

AddUserForm::AddUserForm(
    DBComms* db,
    QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AddUserForm)
    , db(db)
{
    ui->setupUi(this);

    fHardware = new UserHardwareForm(db, this);
    fUser = new UserForm(db, this);

    ui->horizontalLayout_2->addWidget(fUser);
    ui->horizontalLayout_2->addWidget(fHardware);

    connect(fHardware,
            &UserHardwareForm::addressChosen,
            this,
            qOverload<const DBComms::PhysAddress&>
                (&AddUserForm::setSwitchesCompleter));


    // QStringList streetList = db->getStreetList();
    lStreet = new CustomCBox(this, db->getStreetList());
    ui->NameForm->addWidget(lStreet);
    connect(lStreet, &QComboBox::currentTextChanged,
            this, &AddUserForm::setBuildingsCompleter);
    connect(ui->lHouseNo, &QComboBox::editTextChanged,
            this, qOverload<>(&AddUserForm::setSwitchesCompleter));
    connect(ui->cSwitch, &QComboBox::currentTextChanged,
            this, &AddUserForm::setPortsCompleter);
    connect(ui->pushButton, &QPushButton::clicked,
            this, &AddUserForm::saveUserInfo);

    ui->AddrForm->insertRow(0, tr("Street"), lStreet);

    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // ui->horizontalLayout->setSizeConstraint(QLayout::SetNoConstraint);
}

AddUserForm::~AddUserForm()
{
    delete ui;
}

void AddUserForm::setBuildingsCompleter(const QString& text) {
    auto buildingsList = db->getBuildingsForStreet(text);

    ui->lHouseNo->clear();
    ui->lHouseNo->addItems(buildingsList);
}

void AddUserForm::setSwitchesCompleter() {
    setSwitchesCompleter({lStreet->currentText(),
                          ui->lHouseNo->currentText()});
    // auto completer = new QCompleter(std::move())
}

void AddUserForm::setSwitchesCompleter(const DBComms::PhysAddress& addr)
{
    ui->cSwitch->clear();
    auto switchesList =
        db->getSwitchesAt(addr);
    auto* model = qobject_cast<QStandardItemModel*>
        (ui->cSwitch->model());

    for (const auto& a : switchesList) {
        int t = ui->cSwitch->count();
        ui->cSwitch->addItem(a.title);
        model->item(t)->setEnabled(a.capacity > a.used);
    }
}

void AddUserForm::setPortsCompleter(const QString& sw) {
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
    auto IIN = ui->lIIN->text().rightJustified(12, '0');
    bool correctIIN = ui->lIIN->hasAcceptableInput() &&
                      (IIN.length() == 12);

    auto uMAC = ui->lUserMAC->text();
    bool correctMAC = ui->lUserMAC->hasAcceptableInput();

    bool apartNotEmpty = !ui->lApartNo->text().isEmpty();
    bool nameNotEmpty = !ui->lName->text().isEmpty();
    bool surnameNotEmpty = !ui->lSurname->text().isEmpty();

    if (!(correctIIN && correctMAC && apartNotEmpty && nameNotEmpty)) {
        ui->pushButton->setText("mistaek");
        return;
    }

    const auto& sw = ui->cSwitch->currentText();
    const auto& port = ui->cPort->currentText();

    DBComms::User user{
        ui->lSurname->text(),
        ui->lName->text(),
        ui->lPatronym->text(),
        IIN};
    DBComms::PhysAddress addr{lStreet->currentText(),
                              ui->lHouseNo->currentText()};
    DBComms::UserHW uRouter{
        user.name + " apt " + ui->lApartNo->text(),
        uMAC,
        std::move(addr),
        ui->lApartNo->text().toInt()
    };

    int uid = db->addUser(user);
    bool res = db->addUserHw(uid, uRouter);
    res &= db->connectUserToComm(uMAC, sw, port);
    ui->pushButton->setText(res ? "saved" : "error");
}
