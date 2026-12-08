#include "homepane.h"
#include "ui_homepane.h"
#include "../datamanagement/datamanagement.h"
#include <QFileDialog>

HomePane::HomePane(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::HomePane){
    ui->setupUi(this);
    QString baseDir = DataManagement::getBaseDir();
    ui->dataLocationDisplayLabel->setText(baseDir);

    QString backupDir = DataManagement::getBackupDir();
    ui->dataBackupLocationLabel->setText(backupDir);
    connect(ui->changeDataLocationButton, &QPushButton::clicked, this, &HomePane::updateBaseDir);
    connect(ui->changeBackupLocationButton, &QPushButton::clicked, this, &HomePane::updateBackupDir);
    connect(ui->backupButton, &QPushButton::clicked, this, [this]{ emit backup(); });
}

HomePane::~HomePane(){
    delete ui;
}

void HomePane::setBackupEnabled(bool enabled){
    ui->backupButton->setDisabled(!enabled);
}

void HomePane::updateBaseDir(){
    QString newBaseDir = QFileDialog::getExistingDirectory(nullptr,
                                                           "Select A Location To Save Data",
                                                           ui->dataLocationDisplayLabel->text());
    if(!newBaseDir.isEmpty()){
        ui->dataLocationDisplayLabel->setText(newBaseDir);
        DataManagement::setBaseDir(newBaseDir);
    }
}

void HomePane::updateBackupDir(){
    QString newBackupDir = QFileDialog::getExistingDirectory(nullptr,
                                                             "Select A Location To Save Backup Data",
                                                             ui->dataBackupLocationLabel->text());
    if(!newBackupDir.isEmpty()){
        ui->dataBackupLocationLabel->setText(newBackupDir);
        DataManagement::setBackupDir(newBackupDir);
    }
}
