#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QItemSelectionModel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    model = new CredentialsListModel(this);
    ui->listView->setModel(model);

    connect(ui->listView->selectionModel(),
            &QItemSelectionModel::currentChanged,
            this,
            &MainWindow::onCredentialSelected);

    connect(ui->addButton, &QPushButton::clicked, this, [this]() {
        const QModelIndex idx = model->addEmpty();

        ui->listView->setCurrentIndex(idx);
        ui->listView->scrollTo(idx);

        ui->nameEdit->clear();
        ui->resourceEdit->clear();
        ui->usernameEdit->clear();
        ui->passwordEdit->clear();

        setAllReadOnly(false);

        setAllEditButtonsText("Save");

        ui->nameEdit->setFocus();
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onCredentialSelected(const QModelIndex &current, const QModelIndex & /*previous*/)
{
    if (!current.isValid()) {
        clearRightPanel();
        setAllReadOnly(true);
        setAllEditButtonsText("Edit");
        return;
    }

    const Credentials &cred = model->credentialAt(current.row());

    ui->nameEdit->setText(cred.get_name());
    ui->resourceEdit->setText(cred.get_resource());
    ui->usernameEdit->setText(cred.get_username());
    ui->passwordEdit->setText(cred.get_password());

    setAllReadOnly(true);
    setAllEditButtonsText("Edit");
}

void MainWindow::on_nameEditpushButton_clicked()
{
    changeEditMode(*ui->nameEdit, *ui->nameEditpushButton, CredentialsListModel::NameRole);
}

void MainWindow::on_resourceEditPushButton_clicked()
{
    changeEditMode(*ui->resourceEdit, *ui->resourceEditPushButton, CredentialsListModel::ResourceRole);
}

void MainWindow::on_usernameEditPushButton_clicked()
{
    changeEditMode(*ui->usernameEdit, *ui->usernameEditPushButton, CredentialsListModel::UsernameRole);
}

void MainWindow::on_passwordEditPushButton_clicked()
{
    changeEditMode(*ui->passwordEdit, *ui->passwordEditPushButton, CredentialsListModel::PasswordRole);
}

void MainWindow::changeEditMode(QLineEdit &lineEdit,
                                QPushButton &pushButton,
                                CredentialsListModel::Roles role)
{
    const QModelIndex idx = ui->listView->currentIndex();
    if (!idx.isValid())
        return;

    const bool nowReadOnly = !lineEdit.isReadOnly();
    lineEdit.setReadOnly(nowReadOnly);
    pushButton.setText(nowReadOnly ? "Edit" : "Save");

    if (nowReadOnly) {
        model->setData(idx, lineEdit.text(), role);
    } else {
        lineEdit.setFocus();
        lineEdit.selectAll();
    }
}

void MainWindow::setAllReadOnly(bool ro)
{
    ui->nameEdit->setReadOnly(ro);
    ui->resourceEdit->setReadOnly(ro);
    ui->usernameEdit->setReadOnly(ro);
    ui->passwordEdit->setReadOnly(ro);
}

void MainWindow::setAllEditButtonsText(const QString &text)
{
    ui->nameEditpushButton->setText(text);
    ui->resourceEditPushButton->setText(text);
    ui->usernameEditPushButton->setText(text);
    ui->passwordEditPushButton->setText(text);
}

void MainWindow::clearRightPanel()
{
    ui->nameEdit->clear();
    ui->resourceEdit->clear();
    ui->usernameEdit->clear();
    ui->passwordEdit->clear();
}
