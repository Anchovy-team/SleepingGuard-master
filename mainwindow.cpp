#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //view = new QListView;
    //view->setParent(this);

    model = new CredentialsListModel(view);

    //view->setModel(model);
    ui->listView->setModel(model);

    QObject::connect(ui->listView->selectionModel(),&QItemSelectionModel::currentChanged, this, &MainWindow::onCredentialSelected);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onCredentialSelected(const QModelIndex &current,
                          const QModelIndex &previous)
{
    if (!current.isValid())
        return;

    const Credentials &cred = model->credentialAt(current.row());
    ui->nameEdit->setText(cred.get_name());
    ui->usernameEdit->setText(cred.get_username());
    ui->resourceEdit->setText(cred.get_resource());
    ui->passwordEdit->setText(cred.get_password());
}
