#include "manageProfile.h"

manageProfile::manageProfile(QObject *parent)
    : QAbstractItemModel(parent)
{
}

QVariant manageProfile::headerData(int section, Qt::Orientation orientation, int role) const
{
    // FIXME: Implement me!
}

QModelIndex manageProfile::index(int row, int column, const QModelIndex &parent) const
{
    // FIXME: Implement me!
}

QModelIndex manageProfile::parent(const QModelIndex &index) const
{
    // FIXME: Implement me!
}

int manageProfile::rowCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return 0;

    // FIXME: Implement me!
}

int manageProfile::columnCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return 0;

    // FIXME: Implement me!
}

QVariant manageProfile::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    // FIXME: Implement me!
    return QVariant();
}
