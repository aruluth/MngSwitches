#include "importwidget.h"
#include "switchSpecific/AbstractSwitchDriver.h"
#include "switchSpecific/eltexmes1124.h"
#include "switchSpecific/snr_s2985g.h"
#include "ui_importwidget.h"
#include "util/addnewuserdialog.h"
#include <QString>
#include <QButtonGroup>
#include <QCompleter>
#include <QRadioButton>
#include <QPushButton>
#include <QMessageBox>

ImportWidget::ImportWidget(DBComms* db,
                           SwitchesListModel *swlm,
                           QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ImportWidget)
    , db(db)
{
    ui->setupUi(this);

    auto eltex = std::make_unique<EltexMES1124>();
    auto snr = std::make_unique<SNR_S2985G>();

    newUserDialog = new AddNewUserDialog(db, this);

    parsers.insert({"Eltex MES1124", std::move(eltex)});
    parsers.insert({"SNR-S2985G-24T-POE-E", std::move(snr)});

    switchesBox = new SwitchComboBox(swlm, true, this);
    ui->gridLayout->addWidget(switchesBox, 0, 1);
}

ImportWidget::~ImportWidget()
{
    delete ui;
}



void ImportWidget::on_bParse_clicked()
{
    eraseTable();

    auto sw = switchesBox->currentSwitch();
    if (!sw) {
        QMessageBox(tr("Switch not selected"),
                    tr("Select the switch, bitte schoen"),
                    QMessageBox::Warning,
                    QMessageBox::Button::Ok,
                    0, 0, this).exec();
        return;
    }

    // const auto& sw = switches.at(ui->cSwitches->currentData().toString()).get();
    Q_ASSERT(parsers.contains(sw->model->type));
    const auto& parser = parsers.at(sw->model->type);
    const auto& text = ui->fArpTable->toPlainText();
    if (text.isEmpty()) return;
    auto data = parser->parseMacTable(text); // {port - {macs}}
    QList<QStringView> allMacs;
    auto uplinkPorts = db->getUplinkPorts(sw);
    for (auto it = data.cbegin();
         it != data.cend();
         ++it) {
        if (uplinkPorts.contains(it.key()))
            continue;
        allMacs.reserve(allMacs.size() + it.value().size());
        for (const auto& v : it.value())
            allMacs.append(v);
    }
    auto macMap = db->getMacAddrsInfo(allMacs);  // {mac - <user, username>}
    // qDebug() << macMap;
    int row_count = 0;
    ui->tParsedInfo->setRowCount(allMacs.size());
    int curRow = 0;

    // port - mac - user - userid - apply - ignore
    for (auto it = data.cbegin(); it != data.cend(); ++it) {
        if (it.key() == parser->self) {
            ui->tParsedInfo->removeRow(
                ui->tParsedInfo->rowCount()-1);
            if (it.value().contains(sw->mac))
                continue;

            QString fmt = tr("Mismatched MAC addresses:\n"
                             "MAC of self in this table: %1\n"
                             "MAC of the selected switch: %2")
                            .arg(it.value().at(0))
                            .arg(sw->mac);
            QMessageBox msg(
                QMessageBox::Icon::Warning,
                tr("Different MACs"),
                fmt,
                QMessageBox::Button::Abort,
                this);
            msg.exec();
            break;
        }

        ui->tParsedInfo->setItem(curRow, 0,
            new QTableWidgetItem(it.key()));
        if (it.value().size() > 1)
            ui->tParsedInfo->setSpan(curRow, 0, it.value().size(), 1);

        auto grp = new QButtonGroup(ui->tParsedInfo);
        bool isSetForGroup = false;
        foreach (auto& mac, it.value()) {
            ui->tParsedInfo->setItem(curRow, 1, new QTableWidgetItem(mac));
            auto *rbApply = new QRadioButton(ui->tParsedInfo);
            auto *rbIgnore = new QRadioButton(ui->tParsedInfo);
            grp->addButton(rbApply, curRow * 2);
            grp->addButton(rbIgnore, curRow * 2 + 1);
            ui->tParsedInfo->setCellWidget(curRow, 4, rbApply);
            ui->tParsedInfo->setCellWidget(curRow, 5, rbIgnore);

            if (macMap.contains(mac)) {
                auto [userId, userName] = macMap.value(mac);
                ui->tParsedInfo->setItem(curRow, 2, new QTableWidgetItem(userName));
                ui->tParsedInfo->setItem(curRow, 3, new QTableWidgetItem(QString::number(userId)));
                rbApply->setChecked(true);
                isSetForGroup = true;
            } else {
                auto* btn = createNewUserBtn(
                    curRow,
                    mac,
                    sw,
                    rbApply);
                ui->tParsedInfo->setCellWidget(curRow, 2, btn);
                if (!isSetForGroup)
                    rbIgnore->setChecked(true);
                rbApply->setEnabled(false);
            }
            curRow++;
        }
    }
}

QPushButton* ImportWidget::createNewUserBtn(
    int row,
    const QString& userMac,
    DBComms::SwitchPtr sw,
    QRadioButton* btnToCheck) {

    auto btn = new QPushButton(tr("Add new..."), ui->tParsedInfo);
    connect(btn, &QPushButton::clicked, this, [=, this]{
        newUserDialog->presetMac(userMac);
        newUserDialog->presetAddr(sw->address);

        connect(newUserDialog,
                &AddNewUserDialog::passUserData,
                this,
                [=, this](QPair<int, DBComms::User> p){
            auto [uid, user] = p;
            auto uname =
                QString("%1 %2")
                    .arg(user.surname, user.name);
            auto* nameLabel = new QTableWidgetItem(uname);
            auto* uidLabel = new QTableWidgetItem(QString::number(uid));
            btnToCheck->setChecked(true);
            btnToCheck->setEnabled(true);
            ui->tParsedInfo->setItem(row, 2, nameLabel);
            ui->tParsedInfo->setItem(row, 3, uidLabel);
        });

        connect(newUserDialog,
            &AddNewUserDialog::accepted,
            this,
            [=] {btn->setVisible(false); });

        newUserDialog->open();
    });
    return btn;
}

void ImportWidget::on_bErase_clicked()
{
    ui->fArpTable->clear();
    eraseTable();
}

void ImportWidget::eraseTable() {
    ui->tParsedInfo->clearContents();
    // qDeleteAll(ui->tParsedInfo->findChildren<QWidget*>());
    qDeleteAll(ui->tParsedInfo->findChildren<QRadioButton*>());
    qDeleteAll(ui->tParsedInfo->findChildren<QButtonGroup*>());
    ui->tParsedInfo->setRowCount(0);
}

void ImportWidget::on_bImport_clicked()
{
    QVariantList ports, macs, descs;
    QString lastPort; // qt table spans are difficult
                      // can't get the beginning of a span
                      // in a convenient way
    auto* table = ui->tParsedInfo;
    auto cell = [table=table](int row, int col) {
        return table->item(row, col);
    };

    for (int row = 0; row < table->rowCount(); row++) {
        if (auto* portCell = cell(row, 0);
            portCell != nullptr)
            lastPort = portCell->text();

        auto* applyWidget = qobject_cast<QRadioButton*>(table->cellWidget(row, 4));
        if (applyWidget->isChecked()) {
            auto* macCell = cell(row, 1);
            auto* descCell = cell(row, 2);

            auto mac = macCell->text();
            auto desc = descCell->text();
            ports << lastPort;
            macs << mac;
            descs << desc;
        }
    }

    const auto& sw = switchesBox->currentSwitch();
    db->dropConnectionsFromSwitch(sw);
    db->addConnections(
        sw,
        std::move(ports),
        std::move(macs),
        std::move(descs));

    emit update();
}

