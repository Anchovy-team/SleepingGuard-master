#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QCoreApplication>
#include <QDir>
#include <QItemSelectionModel>
#include <QTimer>
#include <QSignalBlocker>
#include <random>
#include <QByteArray>
#include <openssl/evp.h>
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <QDebug>
#include <array>
#include <vector>

void generate_key_iv(unsigned char key[32], unsigned char iv[16]) {
    std::random_device rd;
    for (int i = 0; i < 32; ++i) key[i] = static_cast<unsigned char>(rd());
    for (int i = 0; i < 16; ++i) iv[i] = static_cast<unsigned char>(rd());
}

int encrypt(unsigned char* plaintext, int plaintext_len,
            unsigned char* key, unsigned char* iv,
            unsigned char* ciphertext)
{
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    int len, ciphertext_len;

    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);
    EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len);
    ciphertext_len = len;
    EVP_EncryptFinal_ex(ctx, ciphertext + len, &len);
    ciphertext_len += len;

    EVP_CIPHER_CTX_free(ctx);
    return ciphertext_len;
}

int decrypt(unsigned char* ciphertext, int ciphertext_len,
            unsigned char* key, unsigned char* iv,
            unsigned char* plaintext)
{
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    int len, plaintext_len;

    EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);
    EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len);
    plaintext_len = len;
    EVP_DecryptFinal_ex(ctx, plaintext + len, &len);
    plaintext_len += len;

    EVP_CIPHER_CTX_free(ctx);
    return plaintext_len;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , passwordVisible(false)
{
    ui->setupUi(this);

    setWindowTitle("Sleeping Guard");
    setWindowIcon(QIcon(":/icons/resources/app.ico"));
    ui->nameEdit->setPlaceholderText("Account name");
    ui->resourceEdit->setPlaceholderText("Website or resource");
    ui->usernameEdit->setPlaceholderText("Username or email");
    //ui->passwordEdit->setPlaceholderText("Password");

    model = new CredentialsListModel(this);
    ui->listView->setModel(model);

    const QString jsonPath =
        QDir(QCoreApplication::applicationDirPath()).filePath("credentials.json");

    model->load(jsonPath);

    auto autosave = [this, jsonPath]() { model->save(jsonPath); };
    connect(model, &QAbstractItemModel::dataChanged, this, autosave);
    connect(model, &QAbstractItemModel::rowsInserted, this, autosave);
    connect(model, &QAbstractItemModel::rowsRemoved,  this, autosave);
    connect(model, &QAbstractItemModel::modelReset,   this, autosave);

    QTimer::singleShot(0, this, [this]() {
        if (model->rowCount() > 0)
            ui->listView->setCurrentIndex(model->index(0, 0));
    });

    ui->deleteButton->setEnabled(false);

    connect(ui->listView->selectionModel(),
            &QItemSelectionModel::currentChanged,
            this,
            [this](const QModelIndex &cur, const QModelIndex &prev)
            {
                if (editMode) {
                    if (!validate()) {
                        if (prev.isValid()) {
                            QSignalBlocker b(ui->listView->selectionModel());
                            ui->listView->setCurrentIndex(prev);
                        }
                        ui->nameEdit->setFocus();
                        return;
                    }

                    if (prev.isValid())
                        saveToModel(prev.row(), 'e');

                    setEditMode(false);
                }

                passwordVisible = false;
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
                saveToModel(curIdx.row(), 'a');

            setEditMode(false);
        }

        const QModelIndex idx = model->addEmpty();
        ui->listView->setCurrentIndex(idx);
        ui->listView->scrollTo(idx);

        ui->nameEdit->clear();
        ui->resourceEdit->clear();
        ui->usernameEdit->clear();
        ui->passwordEdit->clear();
        passwordVisible = false;

        ui->passwordEdit->setEchoMode(QLineEdit::Normal);
        ui->passwordEdit->setReadOnly(false);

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

            saveToModel(idx.row(), 'a');
            setEditMode(false);
        }
    });

    connect(ui->deleteButton, &QPushButton::clicked, this, [this]() {
        const QModelIndex idx = ui->listView->currentIndex();
        if (!idx.isValid())
            return;

        const int row = idx.row();
        setEditMode(false);

        /*if (!keyService.delete_keys(row)) {
            qWarning() << "Failed to delete keys from vault!";
            return;
        }*/

        if (!model->removeRow(row))
            return;

        ui->listView->clearSelection();
        passwordVisible = false;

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

void MainWindow::setEditMode(bool enabled)
{
    editMode = enabled;

    ui->nameEdit->setReadOnly(!enabled);
    ui->resourceEdit->setReadOnly(!enabled);
    ui->usernameEdit->setReadOnly(!enabled);

    if (enabled) {
        ui->passwordEdit->setReadOnly(false);
        if (!passwordVisible)
            ui->passwordEdit->setEchoMode(QLineEdit::Normal);
    } else {
        ui->passwordEdit->setReadOnly(true);
        if (!passwordVisible)
            ui->passwordEdit->setEchoMode(QLineEdit::Password);
    }

    ui->deleteButton->setEnabled(!enabled);
    ui->editSaveButton->setText(enabled ? "Save" : "Edit");
}

void MainWindow::loadFromModel(int row)
{
    const Credentials &c = model->credentialAt(row);

    ui->nameEdit->setText(c.get_name());
    ui->resourceEdit->setText(c.get_resource());
    ui->usernameEdit->setText(c.get_username());

    ui->passwordEdit->setEchoMode(QLineEdit::Password);
    ui->passwordEdit->setReadOnly(true);

    if (!c.get_password().isEmpty()) {
        ui->passwordEdit->setText(QStringLiteral("********"));
    } else {
        ui->passwordEdit->clear();
    }

    passwordVisible = false;
}

void MainWindow::saveToModel(int row, char mode)
{
    model->setData(model->index(row, 0), ui->nameEdit->text().trimmed(),
                   CredentialsListModel::NameRole);
    model->setData(model->index(row, 0), ui->resourceEdit->text().trimmed(),
                   CredentialsListModel::ResourceRole);
    model->setData(model->index(row, 0), ui->usernameEdit->text().trimmed(),
                   CredentialsListModel::UsernameRole);

    QString plain = ui->passwordEdit->text();
    if (!plain.isEmpty() && plain != "********") {
        QByteArray plaintext = plain.toUtf8();

        unsigned char key[32];
        unsigned char iv[16];
        generate_key_iv(key, iv);

        int ciphertext_len = plaintext.size() + AES_BLOCK_SIZE;
        std::vector<unsigned char> ciphertext(ciphertext_len);

        int actual_len = encrypt(reinterpret_cast<unsigned char*>(plaintext.data()),
                                 plaintext.size(), key, iv, ciphertext.data());

        QByteArray encData =
            QByteArray(reinterpret_cast<char*>(ciphertext.data()), actual_len).toBase64();

        model->setData(model->index(row, 0), encData,
                       CredentialsListModel::PasswordRole);

        if (!keyService.ping() || !keyService.login("tungtung")) {
            qWarning() << "Vault unreachable! Cannot save password.";
            return;
        }

        if (mode == 'e') {
            keyService.edit_keys(row,
                                 reinterpret_cast<char*>(key),
                                 reinterpret_cast<char*>(iv));
        } else {
            keyService.add_keys(reinterpret_cast<char*>(key),
                                reinterpret_cast<char*>(iv));
        }
    }

    passwordVisible = false;
    setEditMode(false);
}

bool MainWindow::validate()
{
    auto mark = [](QLineEdit *le) {
        bool bad = le->text().trimmed().isEmpty();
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

void MainWindow::on_showPassword_clicked()
{
    QModelIndex idx = ui->listView->currentIndex();
    if (!idx.isValid())
        return;

    QByteArray encData = model->credentialAt(idx.row()).get_password();
    QByteArray ciphertext = QByteArray::fromBase64(encData);

    if (!keyService.ping() || !keyService.login("tungtung")) {
        qWarning() << "Vault unreachable!";
        return;
    }

    auto [key, iv] = keyService.get_keys(idx.row());

    std::vector<unsigned char> plaintext(ciphertext.size());
    int len = decrypt(reinterpret_cast<unsigned char*>(ciphertext.data()),
                      ciphertext.size(),
                      key.data(), iv.data(),
                      plaintext.data());

    QString password =
        QString::fromUtf8(reinterpret_cast<char*>(plaintext.data()), len);

    passwordVisible = true;
    ui->passwordEdit->setText(password);
    ui->passwordEdit->setEchoMode(QLineEdit::Normal);
    ui->passwordEdit->setReadOnly(false);
    ui->passwordEdit->setFocus();
}
