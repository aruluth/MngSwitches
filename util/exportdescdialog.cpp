#include "exportdescdialog.h"
#include "ui_exportdescdialog.h"
#include "../switchSpecific/snr_s2985g.h"
#include "../switchSpecific/eltexmes1124.h"

ExportDescDialog::ExportDescDialog(DBComms *db, DBComms::SwitchPtr sw, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ExportDescDialog)
    , sw(sw)
    , db(db)
{
    ui->setupUi(this);
    connect(ui->checkBox, &QCheckBox::checkStateChanged,
            this, &ExportDescDialog::clearSet);

    auto eltex = std::make_unique<EltexMES1124>();
    auto snr = std::make_unique<SNR_S2985G>();

    drivers.insert({"Eltex MES1124", std::move(eltex)});
    drivers.insert({"SNR-S2985G-24T-POE-E", std::move(snr)});

    clearSet(ui->checkBox->checkState());
    connect(this, &QDialog::finished, this, &QDialog::close);
}

ExportDescDialog::~ExportDescDialog()
{
    delete ui;
}

void ExportDescDialog::clearSet(Qt::CheckState state)
{
    const auto descriptions = db->getDescriptions(sw);
    const auto& model = sw->model->type;
    ui->plainTextEdit->setPlainText(
        drivers.at(model)->createDescUpdateScript(
            descriptions,
            state == Qt::Checked));
}
