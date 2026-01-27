#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QCoreApplication>
#include <QDir>
#include <QItemSelectionModel>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Sleeping Guard");
    setWindowIcon(QIcon(":/icons/resources/app.ico"));

    model = new CredentialsListModel(this);
    ui->listView->setModel(model);

    const QString jsonPath = QDir(QCoreApplication::applicationDirPath()).filePath("credentials.json");

    model->load(jsonPath);

    auto autosave = [this, jsonPath]() { model->save(jsonPath); };

    connect(model, &QAbstractItemModel::dataChanged, this, [=] { autosave(); });
    connect(model, &QAbstractItemModel::rowsInserted, this, [=] { autosave(); });
    connect(model, &QAbstractItemModel::rowsRemoved,  this, [=] { autosave(); });
    connect(model, &QAbstractItemModel::modelReset,   this, [=] { autosave(); });

    QTimer::singleShot(0, this, [this]() {
        if (model->rowCount() > 0)
            ui->listView->setCurrentIndex(model->index(0, 0));
    });

    ui->deleteButton->setEnabled(false);

    connect(ui->listView->selectionModel(),
            &QItemSelectionModel::currentChanged,
            this,
            [this](const QModelIndex &cur, const QModelIndex &prev) {

                if (editMode) {
                    if (!validate()) {
                        if (prev.isValid()) {
                            QSignalBlocker b(ui->listView->selectionModel());
                            ui->listView->setCurrentIndex(prev);
                        }
                        ui->nameEdit->setFocus();
                        return;
                    }

                    const QModelIndex curIdx = ui->listView->currentIndex();
                    if (curIdx.isValid())
                        saveToModel(curIdx.row());

                    setEditMode(false);
                }

                ui->deleteButton->setEnabled(cur.isValid());

                if (cur.isValid())
                    loadFromModel(cur.row());
                else {
                    ui->nameEdit->clear();
                    ui->resourceEdit->clear();
                    ui->usernameEdit->clear();
                    ui->passwordEdit->clear();
                }

                setEditMode(false);
            });

    connect(ui->addButton, &QPushButton::clicked, this, [this]() {

        if (editMode) {
            if (!validate()) {
                ui->nameEdit->setFocus();
                return;
            }

            const QModelIndex curIdx = ui->listView->currentIndex();
            if (curIdx.isValid())
                saveToModel(curIdx.row());

            setEditMode(false);
        }

        const QModelIndex idx = model->addEmpty();
        ui->listView->setCurrentIndex(idx);
        ui->listView->scrollTo(idx);

        ui->nameEdit->clear();
        ui->resourceEdit->clear();
        ui->usernameEdit->clear();
        ui->passwordEdit->clear();

        setEditMode(true);
        ui->nameEdit->setFocus();
    });

    connect(ui->editSaveButton, &QPushButton::clicked, this, [this]() {
        const QModelIndex idx = ui->listView->currentIndex();
        if (!idx.isValid())
            return;

        if (!editMode) {
            setEditMode(true);
        } else {
            if (!validate())
                return;

            saveToModel(idx.row());
            setEditMode(false);
        }
    });

    connect(ui->deleteButton, &QPushButton::clicked, this, [this]() {
        const QModelIndex idx = ui->listView->currentIndex();
        if (!idx.isValid())
            return;

        const int row = idx.row();

        setEditMode(false);

        if (!model->removeRow(row))
            return;

        const int count = model->rowCount();
        if (count <= 0) {
            ui->nameEdit->clear();
            ui->resourceEdit->clear();
            ui->usernameEdit->clear();
            ui->passwordEdit->clear();
            ui->deleteButton->setEnabled(false);
            return;
        }

        const int newRow = qMin(row, count - 1);
        const QModelIndex newIdx = model->index(newRow, 0);
        ui->listView->setCurrentIndex(newIdx);
        ui->listView->scrollTo(newIdx);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::selectFirst()
{
    if (model->rowCount() == 0)
        return;

    const QModelIndex idx = model->index(0, 0);
    ui->listView->setCurrentIndex(idx);
}

void MainWindow::setEditMode(bool enabled)
{
    editMode = enabled;

    ui->nameEdit->setReadOnly(!enabled);
    ui->resourceEdit->setReadOnly(!enabled);
    ui->usernameEdit->setReadOnly(!enabled);
    ui->passwordEdit->setReadOnly(!enabled);

    ui->editSaveButton->setText(enabled ? "Save" : "Edit");
}

void MainWindow::loadFromModel(int row)
{
    const Credentials &c = model->credentialAt(row);

    ui->nameEdit->setText(c.get_name());
    ui->resourceEdit->setText(c.get_resource());
    ui->usernameEdit->setText(c.get_username());
    ui->passwordEdit->setText(c.get_password());
}

void MainWindow::saveToModel(int row)
{
    model->setData(model->index(row, 0), ui->nameEdit->text().trimmed(),
                   CredentialsListModel::NameRole);
    model->setData(model->index(row, 0), ui->resourceEdit->text().trimmed(),
                   CredentialsListModel::ResourceRole);
    model->setData(model->index(row, 0), ui->usernameEdit->text().trimmed(),
                   CredentialsListModel::UsernameRole);
    model->setData(model->index(row, 0), ui->passwordEdit->text(),
                   CredentialsListModel::PasswordRole);
}

bool MainWindow::validate()
{
    auto mark = [](QLineEdit *le) {
        const bool bad = le->text().trimmed().isEmpty();
        le->setProperty("invalid", bad);
        le->style()->unpolish(le);
        le->style()->polish(le);
        return !bad;
    };

    bool ok = true;
    ok &= mark(ui->nameEdit);
    ok &= mark(ui->resourceEdit);
    ok &= mark(ui->usernameEdit);
    ok &= mark(ui->passwordEdit);

    return ok;
}
