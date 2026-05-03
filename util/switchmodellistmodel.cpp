#include "switchmodellistmodel.h"

SwitchModelListModel::SwitchModelListModel(DBComms *db, QObject *parent)
    : QAbstractListModel{parent}
    , db(db)
    , types()
{
    for (auto [i, m] : db->getSwitchTypes())
        types.push_back(m);
}

int SwitchModelListModel::rowCount(const QModelIndex &parent) const
{
    return types.size();
}

QVariant SwitchModelListModel::data(const QModelIndex &index, int role) const
{
    const auto& curModel = types[index.row()];
    if (role == Qt::UserRole)
        return QVariant::fromValue(curModel);
    if (role == Qt::DisplayRole)
        return curModel->type;
    return QVariant();
}