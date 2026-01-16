#ifndef CREDENTIALSDELEGATE_H
#define CREDENTIALSDELEGATE_H

#include <QStyledItemDelegate>
#include <QLineEdit>
#include <QPushButton>
#include <QHBoxLayout>

class CredentialsDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit CredentialsDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent){}

    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

    void setEditorData(QWidget *editor, const QModelIndex &index) const override;

    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

#endif // CREDENTIALSDELEGATE_H
