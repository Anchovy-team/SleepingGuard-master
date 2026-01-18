#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    model = new CredentialsListModel(this);

    ui->listView->setModel(model);

    QObject::connect(ui->listView->selectionModel(),&QItemSelectionModel::currentChanged, this, &MainWindow::onCredentialSelected);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onCredentialSelected(const QModelIndex &current, const QModelIndex &previous)
{
    if (!current.isValid()) return;

    const Credentials &cred = model->credentialAt(current.row());
    ui->nameEdit->setText(cred.get_name());
    ui->usernameEdit->setText(cred.get_username());
    ui->resourceEdit->setText(cred.get_resource());
    ui->passwordEdit->setText(cred.get_password());

    ui->nameEdit->setReadOnly(true);
    ui->resourceEdit->setReadOnly(true);
    ui->usernameEdit->setReadOnly(true);
    ui->passwordEdit->setReadOnly(true);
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

void MainWindow::changeEditMode(QLineEdit &lineEdit, QPushButton &pushButton, CredentialsListModel::Roles role)
{
    lineEdit.setReadOnly(!lineEdit.isReadOnly());
    pushButton.setText(lineEdit.isReadOnly() ? "Edit" : "Save");
    if(lineEdit.isReadOnly()){
        QModelIndex idx = ui->listView->currentIndex();
        if (!idx.isValid())
            return;

        model->setData(idx,
                       lineEdit.text(),
                       role);
    }
}
