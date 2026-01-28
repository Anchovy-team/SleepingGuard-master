#include "CredentialsListModel.h"

#include <QFile>
#include <QFileInfo>
#include <QDir>

#include <QCborArray>
#include <QCborMap>
#include <QCborValue>
#include <QCborParserError>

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
        return {};

    const int row = index.row();
    if (row < 0 || row >= credentialsList.size())
        return {};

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
        return {};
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
        cred.set_password(value.toString().toUtf8());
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

    const QByteArray bytes = f.readAll();

    QCborParserError err{};
    const QCborValue root = QCborValue::fromCbor(bytes, &err);
    if (err.error != QCborError::NoError || !root.isArray())
        return false;

    const QCborArray arr = root.toArray();

    beginResetModel();
    credentialsList.clear();

    for (const QCborValue &v : arr) {
        if (!v.isMap())
            continue;

        const QCborMap m = v.toMap();

        const QCborValue pwVal = m.value("password");
        QByteArray password;

        if (pwVal.isByteArray()) {
            password = pwVal.toByteArray();
        } else if (pwVal.isString()) {
            password = pwVal.toString().toUtf8(); // fallback for old files
        }

        credentialsList.push_back(Credentials(
            m.value("name").toString(),
            m.value("resource").toString(),
            m.value("username").toString(),
            password
            ));
    }

    endResetModel();
    return true;
}

bool CredentialsListModel::save(const QString &path) const
{
    QFileInfo fi(path);
    QDir().mkpath(fi.absolutePath());

    QCborArray arr;

    for (const auto &c : credentialsList) {
        QCborMap m;
        m.insert(QStringLiteral("name"),     QCborValue(c.get_name()));
        m.insert(QStringLiteral("resource"), QCborValue(c.get_resource()));
        m.insert(QStringLiteral("username"), QCborValue(c.get_username()));
        m.insert(QStringLiteral("password"), QCborValue(c.get_password()));
        arr.append(m);
    }

    const QByteArray bytes = QCborValue(arr).toCbor();

    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;

    return f.write(bytes) == bytes.size();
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
