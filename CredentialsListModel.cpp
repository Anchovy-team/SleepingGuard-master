#include "CredentialsListModel.h"

CredentialsListModel::CredentialsListModel(QObject *parent)
    : QAbstractListModel(parent)
{
    credentialsList.push_back(
        Credentials("Coregarty Credentials Firefox",
                    "firefox.com",
                    "coregarty.fek@firefox.com",
                    "12345678")
        );

    credentialsList.push_back(
        Credentials("Coregarty Credentials Google",
                    "google.com",
                    "coregarty.fek@gmail.com",
                    "87654321")
        );
}

int CredentialsListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return credentialsList.size();
}

QVariant CredentialsListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    const int row = index.row();
    if (row < 0 || row >= credentialsList.size())
        return QVariant();

    const Credentials &cred = credentialsList[row];

    switch (role) {
    case Qt::DisplayRole:
    case NameRole:
        return cred.get_name();
    case ResourceRole:
        return cred.get_resource();
    case UsernameRole:
        return cred.get_username();
    case PasswordRole:
        return cred.get_password();
    default:
        return QVariant();
    }
}

bool CredentialsListModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid())
        return false;

    const int row = index.row();
    if (row < 0 || row >= credentialsList.size())
        return false;

    Credentials &cred = credentialsList[row];

    switch (role) {
    case Qt::EditRole:
    case NameRole:
        cred.set_name(value.toString());
        break;
    case ResourceRole:
        cred.set_resource(value.toString());
        break;
    case UsernameRole:
        cred.set_username(value.toString());
        break;
    case PasswordRole:
        cred.set_password(value.toString());
        break;
    default:
        return false;
    }

    QVector<int> changedRoles{role};
    if (role == NameRole || role == Qt::EditRole)
        changedRoles.push_back(Qt::DisplayRole);

    emit dataChanged(index, index, changedRoles);
    return true;
}

Qt::ItemFlags CredentialsListModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::ItemIsEnabled;

    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

QModelIndex CredentialsListModel::addEmpty()
{
    const int row = credentialsList.size();
    beginInsertRows(QModelIndex(), row, row);
    credentialsList.push_back(Credentials("", "", "", ""));
    endInsertRows();
    return index(row, 0);
}

void CredentialsListModel::addCredential(const Credentials &cred)
{
    const int row = credentialsList.size();
    beginInsertRows(QModelIndex(), row, row);
    credentialsList.push_back(cred);
    endInsertRows();
}

const Credentials& CredentialsListModel::credentialAt(int row) const
{
    return credentialsList.at(row);
}

QHash<int, QByteArray> CredentialsListModel::roleNames() const
{
    return {
        {NameRole, "name"},
        {ResourceRole, "resource"},
        {UsernameRole, "username"},
        {PasswordRole, "password"}
    };
}

/*bool CredentialsListModel::insertRows(int position, int rows, const QModelIndex &index)
{
    beginInsertRows(QModelIndex(), position, position+rows-1);

    for (int row = 0; row < rows; ++row) {
        credentialsList.insert(position, "");
    }

    endInsertRows();
    return true;
}

bool CredentialsListModel::removeRows(int position, int rows, const QModelIndex &index)
{
    beginRemoveRows(QModelIndex(), position, position+rows-1);

    for (int row = 0; row < rows; ++row) {
        credentialsList.removeAt(position);
    }

    endRemoveRows();
    return true;
}
*/
