#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QModelIndex>

#include "CredentialsListModel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onCredentialSelected(const QModelIndex &current,
                              const QModelIndex &previous);

    void on_nameEditpushButton_clicked();
    void on_resourceEditPushButton_clicked();
    void on_usernameEditPushButton_clicked();
    void on_passwordEditPushButton_clicked();

private:
    Ui::MainWindow *ui = nullptr;
    CredentialsListModel *model = nullptr;

    void changeEditMode(QLineEdit &lineEdit,
                        QPushButton &pushButton,
                        CredentialsListModel::Roles role);

    void setAllReadOnly(bool ro);
    void setAllEditButtonsText(const QString &text);
    void clearRightPanel();
};

#endif // MAINWINDOW_H
