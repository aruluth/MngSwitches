#include "importwidget.h"
#include "switchSpecific/AbstractSwitchParser.h"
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
#include <functional>

ImportWidget::ImportWidget(DBComms* db, QWidget *parent)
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


    const auto& switchesFromDb = db->getSwitches();
    for (const auto& sw : switchesFromDb) {
        switches.emplace(sw.title, std::ref(sw));

        auto fstr = QString("%1 (%2)").arg(sw.title, sw.model);
        ui->cSwitches->addItem(fstr, QVariant(sw.title));
    }
    ui->cSwitches
      ->completer()
      ->setCompletionMode(QCompleter::InlineCompletion);
}

ImportWidget::~ImportWidget()
{
    delete ui;
}



void ImportWidget::on_bParse_clicked()
{
    eraseTable();

    const auto& sw = getSelectedSwitch();

    // const auto& sw = switches.at(ui->cSwitches->currentData().toString()).get();
    Q_ASSERT(parsers.contains(sw.model));
    const auto& parser = parsers.at(sw.model);
    const auto& text = ui->fArpTable->toPlainText();
    if (text.isEmpty()) return;
    auto data = parser->parseARP(text); // {port - {macs}}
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
            if (it.value().contains(sw.mac))
                continue;

            QString fmt = tr("Mismatched MAC addresses:\n"
                             "MAC of self in this table: %1\n"
                             "MAC of the selected switch: %2")
                            .arg(it.value().at(0))
                            .arg(sw.mac);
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

    connect(ui->tParsedInfo, &QTableView::doubleClicked, this, [=, this](QModelIndex ind){
        qDebug() << "cell " << ind.row() << "x" << ind.column() << ": " << ind.data();
        ind = ind.siblingAtColumn(0);
        qDebug() << "first cell in row: "<< ind.row() << "x" << ind.column() << ": " << ind.data();
    });
}

QPushButton* ImportWidget::createNewUserBtn(
    int row,
    const QString& userMac,
    const DBComms::SwitchInfo& sw,
    QRadioButton* btnToCheck) {

    auto btn = new QPushButton(tr("Add new..."), ui->tParsedInfo);
    connect(btn, &QPushButton::clicked, this, [=, this]{
        newUserDialog->presetMac(userMac);
        newUserDialog->presetAddr(sw.address);

        connect(newUserDialog,
                &AddNewUserDialog::passUserData,
                this,
                [=, this](QPair<int, DBComms::User> p){
            auto [uid, user] = p;
            auto uname =
                QString("%1 %2")
                    .arg(user.surname, user.name);
            auto* nameLabel = new QLabel(uname);
            auto* uidLabel = new QLabel(QString::number(uid));
            btnToCheck->setChecked(true);
            btnToCheck->setEnabled(true);
            ui->tParsedInfo->setCellWidget(row, 2, nameLabel);
            ui->tParsedInfo->setCellWidget(row, 3, uidLabel);
        });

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
            auto mac = cell(row, 1)->text();
            auto desc = cell(row, 2)->text();
            ports << lastPort;
            macs << mac;
            descs << desc;
        }
    }

    db->dropConnectionsFromSwitch(getSelectedSwitch());
    db->addConnections(
        getSelectedSwitch(),
        std::move(ports),
        std::move(macs),
        std::move(descs));

    emit update();
}

const DBComms::SwitchInfo &ImportWidget::getSelectedSwitch() const
{
    auto t = ui->cSwitches->currentData().toString();
    return switches.at(t).get();
}

