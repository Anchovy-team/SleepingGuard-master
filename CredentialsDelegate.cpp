#include "CredentialsDelegate.h"

QWidget *CredentialsDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QWidget *editor = new QWidget(parent);

    QLineEdit *lineEdit = new QLineEdit(editor);
    QPushButton *button = new QPushButton("OK", editor);

    QHBoxLayout *layout = new QHBoxLayout(editor);
    layout->addWidget(lineEdit);
    layout->addWidget(button);
    layout->setContentsMargins(2, 2, 2, 2);

    // Example button behavior
    connect(button, &QPushButton::clicked, editor, [lineEdit]() {
        qDebug() << "Button clicked, text:" << lineEdit->text();
    });

    return editor;
}

void CredentialsDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QLineEdit *lineEdit = editor->findChild<QLineEdit *>();
    lineEdit->setText(index.data(Qt::EditRole).toString());
}

void CredentialsDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QLineEdit *lineEdit = editor->findChild<QLineEdit *>();
    model->setData(index, lineEdit->text(), Qt::EditRole);
}

void CredentialsDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    editor->setGeometry(option.rect);
}
