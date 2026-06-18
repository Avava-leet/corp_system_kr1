#pragma once

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

#include "Encryptor.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onEncryptClicked();
    void onDecryptClicked();

private:
    void setupUI();
    QString selectInputFile();
    QString selectOutputFile(const QString& defaultSuffix);
    void showResult(bool success, const QString& message);

    QLineEdit*  passwordEdit_;
    QPushButton* encryptButton_;
    QPushButton* decryptButton_;
    QLabel*     statusLabel_;

    Encryptor encryptor_;
};
