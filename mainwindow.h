#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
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
    void on_showPassword_clicked();

private:
    Ui::MainWindow *ui = nullptr;
    CredentialsListModel *model = nullptr;
    SGuardKeyService keyService;

    bool editMode = false;
    bool passwordVisible = false;

    void selectFirst();
    void loadFromModel(int row);
    void saveToModel(int row, char mode);

    bool validate();
    void setEditMode(bool enabled);
};

#endif // MAINWINDOW_H
