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
// #include "adduserform.moc"
class CustomCBox : public QComboBox {
    // Q_OBJECT
public:
    CustomCBox(QWidget* parent) : QComboBox(parent) {
        // QComboBox(parent);
        // completer()->setFilterMode(Qt::MatchContains);
    }

    void keyPressEvent(QKeyEvent* e) {
        const auto& completion = completer()->currentCompletion();
        if (completion.size() > 0) {
            if (e->key() == Qt::Key_Tab || e->key() == Qt::Key_Right)
                setCurrentIndex(findText(completion));
        }
        QComboBox::keyPressEvent(e);
    }
};

AddUserForm::AddUserForm(
    DBComms* db,
    QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AddUserForm)
    , db(db)
{
    ui->setupUi(this);
    connect(ui->lStreet, &QComboBox::currentTextChanged,
            this, &AddUserForm::setBuildingsCompleter);
    connect(ui->lHouseNo, &QComboBox::editTextChanged,
            this, &AddUserForm::setSwitchesCompleter);
    connect(ui->cSwitch, &QComboBox::currentTextChanged,
            this, &AddUserForm::setPortsCompleter);
    connect(ui->pushButton, &QPushButton::clicked,
            this, &AddUserForm::saveUserInfo);

    QStringList streetList = db->getStreetList();
    ui->lStreet->addItems(streetList);
    ui->lStreet->completer()->setFilterMode(Qt::MatchContains);
    ui->lStreet->completer()->setCaseSensitivity(Qt::CaseInsensitive);

    auto* wtf = new CustomCBox(this);
    wtf->addItems(streetList);
    wtf->setEditable(true);
    wtf->completer()->setFilterMode(Qt::MatchContains);
    wtf->completer()->setCaseSensitivity(Qt::CaseInsensitive);
    ui->NameForm->addWidget(wtf);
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
    ui->cSwitch->clear();
    auto switchesList =
        db->getSwitchesAt(
            {ui->lStreet->currentText(),
             ui->lHouseNo->currentText()});
    auto* model = qobject_cast<QStandardItemModel*>
        (ui->cSwitch->model());

    for (const auto& a : switchesList) {
        int t = ui->cSwitch->count();
        ui->cSwitch->addItem(a.title);
        model->item(t)->setEnabled(a.capacity > a.used);
    }
    // auto completer = new QCompleter(std::move())
}

void AddUserForm::setPortsCompleter(const QString& sw) {
    ui->cPort->clear();
    auto* model = qobject_cast<QStandardItemModel*>
        (ui->cPort->model());
    for (auto& [i, v] : db->getPortsForSwitch(sw)) {
        int t = ui->cPort->count();
        ui->cPort->addItem(i);
        model->item(t)->setEnabled(!v);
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

    if (!(correctIIN && correctMAC && apartNotEmpty && nameNotEmpty)) {
        ui->pushButton->setText("mistaek");
        return;
    }

    const auto& sw = ui->cSwitch->currentText();
    const auto& port = ui->cPort->currentText();

    DBComms::User user{ui->lName->text(), IIN};
    DBComms::PhysAddress addr{ui->lStreet->currentText(),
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
