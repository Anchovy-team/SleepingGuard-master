#ifndef CREDENTIALSLISTMODEL_H
#define CREDENTIALSLISTMODEL_H

#include <QAbstractListModel>
#include <QVector>
#include <QString>

#include "Credentials.h"
#include "sguardkeyservice.h"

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
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;

    QModelIndex addEmpty();
    void addCredential(const Credentials &cred);

    const Credentials& credentialAt(int row) const;

    //JSON
    bool load(const QString &path);
    bool save(const QString &path) const;
    void clear();

    bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;
    bool removeRow(int row, const QModelIndex &parent = QModelIndex()) {
        return removeRows(row, 1, parent);
    }

protected:
    QHash<int, QByteArray> roleNames() const override;

private:
    QVector<Credentials> credentialsList;
};

#endif // CREDENTIALSLISTMODEL_H
