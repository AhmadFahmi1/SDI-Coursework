#ifndef MANAGEPROFILE_H
#define MANAGEPROFILE_H

#include <QAbstractItemModel>
#include<QWidget>
#include "ui_manageProfile.h">


class manageProfile : public QAbstractItemModel
{
    Q_OBJECT

public:
    explicit manageProfile(QObject *parent = nullptr);

    // Header:
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Basic functionality:
    QModelIndex index(int row, int column,
                      const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

private:
};

#endif // MANAGEPROFILE_H
