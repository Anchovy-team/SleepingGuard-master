#ifndef CREDENTIALSLISTMODEL_H
#define CREDENTIALSLISTMODEL_H

#include <QAbstractListModel>
#include <QObject>

#include "Credentials.h"
///
/// TODO: override [] operator(instead of setData)
////
class CredentialsListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        ResourceRole,
        UsernameRole,
        PasswordRole
    };

    explicit CredentialsListModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    bool setData(const QModelIndex &index, const QVariant &value,
                 int role = Qt::EditRole) override;
    const Credentials &credentialAt(int row) const;

private:
    QVector<Credentials> credentialsList;
};

#endif // CREDENTIALSLISTMODEL_H
