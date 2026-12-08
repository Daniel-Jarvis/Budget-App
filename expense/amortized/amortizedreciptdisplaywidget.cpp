#include "amortizedreciptdisplaywidget.h"
#include "ui_amortizedreciptdisplaywidget.h"
#include "../../datamanagement/sqldatamanagement.h"

AmortizedReciptDisplayWidget::AmortizedReciptDisplayWidget(QWidget *parent)
    : BaseReciptDisplayWidget(parent)
    , ui(new Ui::AmortizedReciptDisplayWidget)
{
    ui->setupUi(this);
}

AmortizedReciptDisplayWidget::~AmortizedReciptDisplayWidget(){
    delete ui;
}

void AmortizedReciptDisplayWidget::setData(QSharedPointer<SaveableData> data){
    recipt = qSharedPointerCast<AmortizedRecipt>(data);
    editableReceipt = *recipt;
    BaseReciptDisplayWidget::setData(data);
    if(recipt->length != 0){
        ui->lengthSpinner->setValue(recipt->length);
        ui->lengthSpinner->setReadOnly(true);
    }
    if(!recipt->amortizationPeriod.isEmpty()){
        ui->periodSelect->setCurrentText(recipt->amortizationPeriod);
        ui->periodSelect->setDisabled(true);
    }
}

QSharedPointer<SaveableData> AmortizedReciptDisplayWidget::getData() const{
    return recipt;
}

void AmortizedReciptDisplayWidget::setEditable(const bool editable){
    BaseReciptDisplayWidget::setEditable(editable);
    if(recipt && recipt->vendor.isEmpty()){
        ui->lengthSpinner->setReadOnly(!editable);
        ui->periodSelect->setDisabled(!editable);
    }
}

void AmortizedReciptDisplayWidget::updateData(){
    BaseReciptDisplayWidget::updateData();
    recipt->amortizationPeriod = editableReceipt.amortizationPeriod;
    recipt->length = editableReceipt.length;
}

void AmortizedReciptDisplayWidget::doInitialize(){
    connect(ui->lengthSpinner, &QSpinBox::valueChanged, this, &AmortizedReciptDisplayWidget::updateLength);
    connect(ui->periodSelect, &QComboBox::currentTextChanged, this, &AmortizedReciptDisplayWidget::updatePeriodType);
    recipt->length = ui->lengthSpinner->value();
    recipt->amortizationPeriod = ui->periodSelect->currentText();
}

QPushButton *AmortizedReciptDisplayWidget::getAddItemButton() const{
    return ui->addItemButton;
}

QLineEdit *AmortizedReciptDisplayWidget::getStoreEdit() const{
    return ui->storeEdit;
}

QDateEdit *AmortizedReciptDisplayWidget::getDateEdit() const{
    return ui->dateEdit;
}

QLineEdit *AmortizedReciptDisplayWidget::getTaxesEdit() const{
    return ui->taxesEdit;
}

QLabel *AmortizedReciptDisplayWidget::getSubtotalDisplay() const{
    return ui->subtotalDisplay;
}

QLabel *AmortizedReciptDisplayWidget::getTotalDisplay() const{
    return ui->totalDisplay;
}

QWidget *AmortizedReciptDisplayWidget::getItemsWidget() const{
    return ui->itemsWidget;
}

QSharedPointer<Recipt> AmortizedReciptDisplayWidget::getRecipt() const{
    return recipt;
}

void AmortizedReciptDisplayWidget::saveData(){
    if(recipt->id == -1){
        SqlDataManagement::saveAmortizedRecipt(recipt);
    } else if(recipt->modified){
        SqlDataManagement::updateAmortizedReceipt(recipt);
    }
}

void AmortizedReciptDisplayWidget::updateLength(){
    editableReceipt.length = ui->lengthSpinner->value();
}

void AmortizedReciptDisplayWidget::updatePeriodType(){
    editableReceipt.amortizationPeriod = ui->periodSelect->currentText();
}
