#include "reciptdialogitem.h"
#include "ui_reciptdialogitem.h"
#include "recipt.h"
#include "expensecategorymanager.h"
#include <QMetaEnum>



ReciptDialogItem::ReciptDialogItem(const ReciptItem &data, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ReciptDialogItem), item(data){
    ui->setupUi(this);

    ui->brandEdit->setText(data.brand);
    ui->priceEdit->setText(QString::number(data.price));
    ui->nameEdit->setText(data.name);
    ui->quantityEdit->setText(QString::number(data.quantity));
    ui->sizeEdit->setText(QString::number(data.size));
    expandLineEdit(ui->brandEdit);
    expandLineEdit(ui->nameEdit);
    expandLineEdit(ui->priceEdit);
    expandLineEdit(ui->quantityEdit);
    expandLineEdit(ui->sizeEdit);
    connect(ui->brandEdit, &QLineEdit::textChanged, this, &ReciptDialogItem::updateBrand);
    connect(ui->nameEdit, &QLineEdit::textChanged, this, &ReciptDialogItem::updateName);
    connect(ui->priceEdit, &QLineEdit::textChanged, this, &ReciptDialogItem::updatePrice);
    connect(ui->quantityEdit, &QLineEdit::textChanged, this, &ReciptDialogItem::updateQuantity);
    connect(ui->sizeEdit, &QLineEdit::textChanged, this, &ReciptDialogItem::updateSize);
    connect(ui->categoryBox, &QComboBox::currentIndexChanged, this, &ReciptDialogItem::updateType);
    connect(ui->removeButton, &QPushButton::clicked, this, [this](){
        emit removeItem();
    });

    QSet<ExpenseCategory> categories = ExpenseCategoryManager::getCategories();
    for(const ExpenseCategory& category : categories){
        ui->categoryBox->addItem(category.name);
    }
    int idx = ui->categoryBox->findText(data.type.name);
    ui->categoryBox->setCurrentIndex(idx);
}

ReciptDialogItem::~ReciptDialogItem()
{
    delete ui;
}

const QString ReciptDialogItem::getBrand(){
    return ui->brandEdit->text();
}

const QString ReciptDialogItem::getName(){
    return ui->nameEdit->text();
}

const int ReciptDialogItem::getQuantity(){
    return ui->quantityEdit->text().toInt();
}

const double ReciptDialogItem::getSize(){
    return ui->sizeEdit->text().toDouble();
}

const float ReciptDialogItem::getPrice(){
    return ui->priceEdit->text().toFloat();
}

const QString ReciptDialogItem::getUnit(){
    return "";// todo, maybe
}

const ExpenseCategory ReciptDialogItem::getType() const{
    return ExpenseCategoryManager::getCategory(ui->categoryBox->currentText());
}

const bool ReciptDialogItem::getEditable() const{
    return editable;
}

void ReciptDialogItem::setEditable(const bool editable){
    this->editable = editable;
    ui->brandEdit->setReadOnly(!editable);
    ui->nameEdit->setReadOnly(!editable);
    ui->priceEdit->setReadOnly(!editable);
    ui->quantityEdit->setReadOnly(!editable);
    ui->categoryBox->setEnabled(editable);
    ui->sizeEdit->setReadOnly(!editable);
    ui->removeButton->setDisabled(!editable);
}

void ReciptDialogItem::setItemStatus(const ItemStatus status){
    item.status = status;
}

void ReciptDialogItem::updatePrice(){
    bool valid;
    float value = ui->priceEdit->text().toFloat(&valid);
    if(!valid && !ui->priceEdit->text().isEmpty()){
        ui->priceEdit->setText(QString::number(item.price, 'f', 2));
    } else {
        item.price = value;
        emit updated(item);
        emit priceUpdated();
    }
    expandLineEdit(ui->priceEdit);
}

void ReciptDialogItem::updateQuantity(){
    bool valid;
    float value = ui->quantityEdit->text().toInt(&valid);
    if(!valid && !ui->quantityEdit->text().isEmpty()){
        ui->quantityEdit->setText(QString::number(item.quantity));
    } else {
        item.quantity = value;
        emit updated(item);
    }
    expandLineEdit(ui->quantityEdit);
}

void ReciptDialogItem::updateSize(){
    bool valid;
    double value = ui->sizeEdit->text().toDouble(&valid);
    if(!valid && !ui->sizeEdit->text().isEmpty()){
        ui->sizeEdit->setText(QString::number(item.size, 'f', 2));
        emit updated(item);
    } else {
        item.size = value;
    }
    expandLineEdit(ui->sizeEdit);
}

void ReciptDialogItem::updateName(){
    item.name = ui->nameEdit->text();
    expandLineEdit(ui->nameEdit);
    emit updated(item);
}

void ReciptDialogItem::updateBrand(){
    item.brand = ui->brandEdit->text();
    expandLineEdit(ui->brandEdit);
    emit updated(item);
}

void ReciptDialogItem::updateType(){
    item.type = ExpenseCategoryManager::getCategory(ui->categoryBox->currentText());
    emit updated(item);
}

void ReciptDialogItem::expandLineEdit(QLineEdit *lineEdit){
    QFontMetrics fm(lineEdit->font());
    int width = fm.horizontalAdvance(lineEdit->text()) + 16;
    lineEdit->setMinimumWidth(width);
    lineEdit->setMaximumWidth(width);
    lineEdit->updateGeometry();
}
