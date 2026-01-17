#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDebug>
#include <QListView>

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

private:
    Ui::MainWindow *ui;

    QListView *view;
    CredentialsListModel* model;

    QVector<Credentials> credentials_list;
};
#endif // MAINWINDOW_H
