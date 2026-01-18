#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDebug>
#include <QListView>
#include <QPushButton>

#include "CredentialsListModel.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onCredentialSelected(const QModelIndex &current,
                              const QModelIndex &previous);

    void on_nameEditpushButton_clicked();

    void on_resourceEditPushButton_clicked();

    void on_usernameEditPushButton_clicked();

    void on_passwordEditPushButton_clicked();

private:
    Ui::MainWindow *ui;

    QListView *view;
    CredentialsListModel* model;

    QVector<Credentials> credentials_list;

    void changeEditMode(QLineEdit& lineEdit, QPushButton& pushButton, CredentialsListModel::Roles role);
};
#endif // MAINWINDOW_H
