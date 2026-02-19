#include "importwidget.h"
#include "switchSpecific/AbstractSwitchParser.h"
#include "switchSpecific/eltexmes1124.h"
#include "switchSpecific/snr_s2985g.h"
#include "ui_importwidget.h"
#include <QString>
#include <QButtonGroup>
#include <QCompleter>
#include <QRadioButton>
#include <QPushButton>

ImportWidget::ImportWidget(DBComms* db, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ImportWidget)
    , db(db)
{
    ui->setupUi(this);

    auto eltex = std::make_unique<EltexMES1124>();
    auto snr = std::make_unique<SNR_S2985G>();

    parsers.insert({"Eltex MES1124", std::move(eltex)});
    parsers.insert({"SNR-S2985G-24T-POE-E", std::move(snr)});

    auto switches = db->getSwitchesAt({});
    for (const auto& sw : switches) {
        auto fstr = QString("%1 (%2)").arg(sw.title, sw.model);
        ui->cSwitches->addItem(fstr, QVariant(sw.model));
    }
    ui->cSwitches->completer()->setCompletionMode(QCompleter::InlineCompletion);
}

ImportWidget::~ImportWidget()
{
    delete ui;
}

void ImportWidget::on_bParse_clicked()
{
    const auto& sw = ui->cSwitches->currentData().toString();

    Q_ASSERT(parsers.contains(sw));
    const auto& parser = parsers.at(sw);
    const auto& text = ui->fArpTable->toPlainText();
    if (text.isEmpty()) return;
    auto data = parser->parseARP(text); // {port - {macs}}
    QList<QStringView> allMacs;
    for (auto it = data.cbegin();
         it != data.cend();
         ++it) {
        allMacs.append(it.value());
    }
    auto macMap = db->getMacAddrsInfo(allMacs);  // {mac - <user, username>}
    qDebug() << macMap;
    int row_count = 0;
    ui->tParsedInfo->setRowCount(allMacs.size());
    int curRow = 0;

    // port - mac - user - userid - apply - ignore
    for (auto it = data.cbegin(); it != data.cend(); ++it) {
        if (it.key() == parser->self) continue;

        ui->tParsedInfo->setItem(curRow, 0,
            new QTableWidgetItem(it.key().toString()));
        if (it.value().size() > 1)
            ui->tParsedInfo->setSpan(curRow, 0, it.value().size(), 1);

        auto* grp = new QButtonGroup(ui->tParsedInfo);
        foreach (auto& macView, it.value()) {
            auto mac = macView.toString().toUpper();
            ui->tParsedInfo->setItem(curRow, 1, new QTableWidgetItem(mac));
            auto *rbApply = new QRadioButton(ui->tParsedInfo);
            auto *rbIgnore = new QRadioButton(ui->tParsedInfo);
            grp->addButton(rbApply);
            grp->addButton(rbIgnore);
            ui->tParsedInfo->setCellWidget(curRow, 4, rbApply);
            ui->tParsedInfo->setCellWidget(curRow, 5, rbIgnore);

            if (macMap.contains(mac)) {
                auto [userId, userName] = macMap.value(mac);
                ui->tParsedInfo->setItem(curRow, 2, new QTableWidgetItem(userName));
                ui->tParsedInfo->setItem(curRow, 3, new QTableWidgetItem(QString::number(userId)));
                rbApply->setChecked(true);
            } else {
                ui->tParsedInfo->setCellWidget(curRow, 2, new QPushButton(tr("Add new...")));
                rbIgnore->setChecked(true);
                rbApply->setEnabled(false);
            }
            curRow++;
        }
    }
}


void ImportWidget::on_bErase_clicked()
{

}


void ImportWidget::on_bImport_clicked()
{

}

