#include "dataeditdialog.h"
#include "ui_dataeditdialog.h"

DataEditDialog::DataEditDialog(QSharedPointer<SaveableData> data, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DataEditDialog){
    ui->setupUi(this);
    setWindowTitle("");
    ui->dataDisplayWidgetHolder->setData(data);
    ui->dataDisplayWidgetHolder->setEditable(true);
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &DataEditDialog::updateData);
}

DataEditDialog::~DataEditDialog(){
    delete ui;
}

void DataEditDialog::setEditable(bool editable){
    ui->dataDisplayWidgetHolder->setEditable(editable);
}

void DataEditDialog::updateData(){
    ui->dataDisplayWidgetHolder->updateData();
}
