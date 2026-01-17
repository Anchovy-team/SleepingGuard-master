#include "CredentialsListModel.h"

CredentialsListModel::CredentialsListModel(QObject *parent)
    : QAbstractListModel{parent}
{
    Credentials cred = Credentials("Coregarty Credentials Firefox", "firefox.com", "coregarty.fek@gmail.com", "12345678");
    credentialsList.push_back(cred);
    cred =  Credentials("Coregarty Credentials Google", "google.com", "coregarty.fek@gmail.com", "12345678");
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);

    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
    credentialsList.push_back(cred);
}

int CredentialsListModel::rowCount(const QModelIndex &parent) const
{
    return credentialsList.count();
}

QVariant CredentialsListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    if (index.row() >= credentialsList.size())
        return QVariant();

    if (role == Qt::DisplayRole){
        return credentialsList.at(index.row()).get_name();
    }
    else
        return QVariant();
}

Qt::ItemFlags CredentialsListModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::ItemIsEnabled;

    return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

bool CredentialsListModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (index.isValid() && role == Qt::EditRole) {

        credentialsList[index.row()].set_name(value.toString());
        emit dataChanged(index, index, {role});
        return true;
    }
    return false;
}
const Credentials &CredentialsListModel::credentialAt(int row) const
{
    return credentialsList.at(row);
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
