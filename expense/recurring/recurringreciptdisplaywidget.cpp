#include "recurringreciptdisplaywidget.h"
#include "ui_recurringreciptdisplaywidget.h"
#include "../../datamanagement/sqldatamanagement.h"

RecurringReciptDisplayWidget::RecurringReciptDisplayWidget(QWidget *parent)
    : BaseReciptDisplayWidget(parent)
    , ui(new Ui::RecurringReciptDisplayWidget){
    ui->setupUi(this);
}

RecurringReciptDisplayWidget::~RecurringReciptDisplayWidget(){
    delete ui;
}

void RecurringReciptDisplayWidget::setData(QSharedPointer<SaveableData> data){
    recipt = qSharedPointerCast<RecurringRecipt>(data);
    editableReceipt = *recipt;
    BaseReciptDisplayWidget::setData(data);
    if(recipt->recurrenceDelay != 0){
        ui->recurrencedelay->setValue(recipt->recurrenceDelay);
        ui->recurrencedelay->setReadOnly(true);
    }
    if(!recipt->periodType.isEmpty()){
        ui->recurrencePeriod->setCurrentText(recipt->periodType);
        ui->recurrencePeriod->setDisabled(true);
    }
}

QSharedPointer<SaveableData> RecurringReciptDisplayWidget::getData() const{
    return recipt;
}

void RecurringReciptDisplayWidget::setEditable(const bool editable){
    BaseReciptDisplayWidget::setEditable(editable);
    if(recipt && recipt->vendor.isEmpty()){
        ui->recurrencedelay->setReadOnly(!editable);
        ui->recurrencePeriod->setDisabled(!editable);
    }
}

void RecurringReciptDisplayWidget::doInitialize(){
    connect(ui->recurrencedelay, &QSpinBox::valueChanged, this, &RecurringReciptDisplayWidget::updateLength);
    connect(ui->recurrencePeriod, &QComboBox::currentTextChanged, this, &RecurringReciptDisplayWidget::updatePeriodType);
    recipt->recurrenceDelay = ui->recurrencedelay->value();
    recipt->periodType = ui->recurrencePeriod->currentText();
}

QPushButton *RecurringReciptDisplayWidget::getAddItemButton() const{
    return ui->addItemButton;
}

QLineEdit *RecurringReciptDisplayWidget::getStoreEdit() const{
    return ui->storeEdit;
}

QDateEdit *RecurringReciptDisplayWidget::getDateEdit() const{
    return ui->dateEdit;
}

QLineEdit *RecurringReciptDisplayWidget::getTaxesEdit() const{
    return ui->taxesEdit;
}

QLabel *RecurringReciptDisplayWidget::getSubtotalDisplay() const{
    return ui->subtotalAmountLabel;
}

QLabel *RecurringReciptDisplayWidget::getTotalDisplay() const{
    return ui->totalAmountLabel;
}

QWidget *RecurringReciptDisplayWidget::getItemsWidget() const{
    return ui->itemsWidget;
}

QSharedPointer<Recipt> RecurringReciptDisplayWidget::getRecipt() const{
    return recipt;
}

void RecurringReciptDisplayWidget::updateData(){
    BaseReciptDisplayWidget::updateData();
    recipt->recurrenceDelay = editableReceipt.recurrenceDelay;
    recipt->periodType = editableReceipt.periodType;
}

void RecurringReciptDisplayWidget::saveData(){
    if(recipt->id == -1){
        SqlDataManagement::saveRecurringRecipt(recipt);
    } else if(recipt->modified){
        SqlDataManagement::updateRecurringReceipt(recipt);
    }
}

void RecurringReciptDisplayWidget::updateLength(){
    editableReceipt.recurrenceDelay = ui->recurrencedelay->value();
}

void RecurringReciptDisplayWidget::updatePeriodType(){
    editableReceipt.periodType = ui->recurrencePeriod->currentText();
}
