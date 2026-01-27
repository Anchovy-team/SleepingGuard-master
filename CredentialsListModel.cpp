#include "CredentialsListModel.h"

#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

CredentialsListModel::CredentialsListModel(QObject *parent)
    : QAbstractListModel(parent)
{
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

void CredentialsListModel::clear()
{
    beginResetModel();
    credentialsList.clear();
    endResetModel();
}

bool CredentialsListModel::load(const QString &path)
{
    QFile f(path);

    if (!f.exists())
        return true;

    if (!f.open(QIODevice::ReadOnly))
        return false;

    QJsonParseError e{};
    const auto doc = QJsonDocument::fromJson(f.readAll(), &e);
    if (e.error != QJsonParseError::NoError || !doc.isArray())
        return false;

    beginResetModel();
    credentialsList.clear();

    for (const auto &v : doc.array()) {
        const auto o = v.toObject();
        credentialsList.push_back(Credentials(
            o["name"].toString(),
            o["resource"].toString(),
            o["username"].toString(),
            o["password"].toString()
        ));
    }

    endResetModel();
    return true;
}

bool CredentialsListModel::save(const QString &path) const
{
    QFileInfo fi(path);
    QDir().mkpath(fi.absolutePath());

    QJsonArray a;
    for (const auto &c : credentialsList) {
        a.append(QJsonObject{
            {"name", c.get_name()},
            {"resource", c.get_resource()},
            {"username", c.get_username()},
            {"password", c.get_password()}
        });
    }

    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;

    f.write(QJsonDocument(a).toJson(QJsonDocument::Indented));
    return true;
}

bool CredentialsListModel::removeRows(int row, int count, const QModelIndex &parent)
{
    if (parent.isValid())
        return false;

    if (row < 0 || count <= 0 || (row + count) > credentialsList.size())
        return false;

    beginRemoveRows(QModelIndex(), row, row + count - 1);
    for (int i = 0; i < count; ++i)
        credentialsList.removeAt(row);
    endRemoveRows();

    return true;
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
