#ifndef CREDENTIALSLISTMODEL_H
#define CREDENTIALSLISTMODEL_H

#include <QAbstractListModel>
#include <QObject>

#include "Credentials.h"

class CredentialsListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    explicit CredentialsListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;
    const Credentials &credentialAt(int row) const;

    // bool insertRows(int position, int rows, const QModelIndex &index = QModelIndex()) override;
    // bool removeRows(int position, int rows, const QModelIndex &index = QModelIndex()) override;

private:
    QVector<Credentials> credentialsList;
};

#endif // CREDENTIALSLISTMODEL_H
