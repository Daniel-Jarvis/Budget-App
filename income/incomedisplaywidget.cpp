#include "incomedisplaywidget.h"
#include "ui_incomedisplaywidget.h"
#include "../datamanagement/sqldatamanagement.h"

IncomeDisplayWidget::IncomeDisplayWidget(QWidget *parent)
    : DataDisplayWidget(parent)
    , ui(new Ui::IncomeDisplayWidget)
{
    ui->setupUi(this);
    connect(ui->amountEdit, &QDoubleSpinBox::valueChanged, this, &IncomeDisplayWidget::updateAmount);
    connect(ui->dateEdit, &QDateEdit::dateChanged, this, &IncomeDisplayWidget::updateDate);
    connect(ui->fromEdit, &QLineEdit::textChanged, this, &IncomeDisplayWidget::updateFrom);
}

IncomeDisplayWidget::~IncomeDisplayWidget()
{
    delete ui;
}

void IncomeDisplayWidget::setData(QSharedPointer<SaveableData> data){
    income = qSharedPointerCast<Income>(data);
    this->editableIncome = *income;
    ui->dateEdit->setDate(income->date);
    ui->amountEdit->setValue(income->amount);
    ui->fromEdit->setText(income->source);
}

QSharedPointer<SaveableData> IncomeDisplayWidget::getData() const{
    return income;
}

void IncomeDisplayWidget::setEditable(const bool editable){
    this->editable = editable;
    ui->amountEdit->setReadOnly(!editable);
    ui->dateEdit->setReadOnly(!editable);
    ui->fromEdit->setReadOnly(!editable);
}

void IncomeDisplayWidget::updateData(){
    income->date = editableIncome.date;
    income->amount = editableIncome.amount;
    income->source = editableIncome.source;
}

void IncomeDisplayWidget::saveData(){
    if(income->id == -1){
        SqlDataManagement::saveIncome(income);
    } else {
        SqlDataManagement::updateIncome(income);
    }
}

void IncomeDisplayWidget::updateDate(){
    editableIncome.date = ui->dateEdit->date();
}

void IncomeDisplayWidget::updateFrom(){
    editableIncome.source = ui->fromEdit->text();
}

void IncomeDisplayWidget::updateAmount(){
    editableIncome.amount = ui->amountEdit->value();
}
