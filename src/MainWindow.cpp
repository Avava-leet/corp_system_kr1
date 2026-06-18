#include "MainWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("File Encryptor");
    setFixedSize(420, 200);
    setupUI();
}

void MainWindow::setupUI()
{
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(14);

    QLabel* passLabel = new QLabel("Password:", central);
    mainLayout->addWidget(passLabel);

    passwordEdit_ = new QLineEdit(central);
    passwordEdit_->setEchoMode(QLineEdit::Password);
    passwordEdit_->setPlaceholderText("Enter encryption password");
    mainLayout->addWidget(passwordEdit_);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    encryptButton_ = new QPushButton("Encrypt file...", central);
    decryptButton_ = new QPushButton("Decrypt file...", central);
    btnLayout->addWidget(encryptButton_);
    btnLayout->addWidget(decryptButton_);
    mainLayout->addLayout(btnLayout);

    statusLabel_ = new QLabel("", central);
    statusLabel_->setWordWrap(true);
    mainLayout->addWidget(statusLabel_);

    connect(encryptButton_, &QPushButton::clicked, this, &MainWindow::onEncryptClicked);
    connect(decryptButton_, &QPushButton::clicked, this, &MainWindow::onDecryptClicked);
}

QString MainWindow::selectInputFile()
{
    return QFileDialog::getOpenFileName(this, "Select file", QString(), "All files (*)");
}

QString MainWindow::selectOutputFile(const QString& defaultSuffix)
{
    return QFileDialog::getSaveFileName(this, "Save as", QString(),
                                        "All files (*)" , nullptr,
                                        QFileDialog::DontConfirmOverwrite);
    (void)defaultSuffix;
}

void MainWindow::showResult(bool success, const QString& message)
{
    statusLabel_->setText(message);
    if (success) {
        QMessageBox::information(this, "Done", message);
    } else {
        QMessageBox::warning(this, "Error", message);
    }
}

void MainWindow::onEncryptClicked()
{
    const QString password = passwordEdit_->text();
    if (password.isEmpty()) {
        showResult(false, "Please enter a password.");
        return;
    }

    const QString inputPath = selectInputFile();
    if (inputPath.isEmpty()) return;

    const QString outputPath = inputPath + ".enc";

    const bool ok = encryptor_.encryptFile(
        inputPath.toStdString(), outputPath.toStdString(), password.toStdString());

    if (ok) {
        showResult(true, "File encrypted successfully:\n" + outputPath);
    } else {
        showResult(false, QString::fromStdString("Encryption failed: " + encryptor_.lastError()));
    }
}

void MainWindow::onDecryptClicked()
{
    const QString password = passwordEdit_->text();
    if (password.isEmpty()) {
        showResult(false, "Please enter a password.");
        return;
    }

    const QString inputPath = selectInputFile();
    if (inputPath.isEmpty()) return;

    QString outputPath = inputPath;
    if (outputPath.endsWith(".enc")) {
        outputPath.chop(4);
    } else {
        outputPath += ".dec";
    }

    const bool ok = encryptor_.decryptFile(
        inputPath.toStdString(), outputPath.toStdString(), password.toStdString());

    if (ok) {
        showResult(true, "File decrypted successfully:\n" + outputPath);
    } else {
        showResult(false, QString::fromStdString("Decryption failed: " + encryptor_.lastError()));
    }
}
