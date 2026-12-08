#include "budgetdialogitem.h"
#include "ui_budgetdialogitem.h"
#include <QMetaEnum>

BudgetDialogItem::BudgetDialogItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BudgetDialogItem)
{
    ui->setupUi(this);
    connect(ui->categoryValue, &QLineEdit::textEdited, this, &BudgetDialogItem::updateValue);
    value = 0;
}

BudgetDialogItem::~BudgetDialogItem()
{
    delete ui;
}

void BudgetDialogItem::setCategory(ExpenseCategory category){
    this->category = category;
    ui->categoryName->setText(category.name);
}

ExpenseCategory BudgetDialogItem::getCategory() const{
    return category;
}

void BudgetDialogItem::setValue(float value){
    this->value = value;
    ui->categoryValue->setText(QString::number(value, 'f', 2));
    emit valueUpdated();
}

float BudgetDialogItem::getValue() const{
    return value;
}

void BudgetDialogItem::setEditable(bool editable){
    ui->categoryValue->setReadOnly(!editable);
}

void BudgetDialogItem::setName(const QString &text){
    ui->categoryName->setText(text);
}

void BudgetDialogItem::updateValue(const QString &editedText){
    bool valid;
    float value = editedText.toFloat(&valid);
    if(editedText.isEmpty()){
        this->value = 0;
    } else if(valid){
        this->value = value;
    } else {
        ui->categoryValue->setText(QString::number(this->value));
    }
    emit valueUpdated();
}


