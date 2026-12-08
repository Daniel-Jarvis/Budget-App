#include "reciptdisplaywidget.h"
#include "ui_reciptdisplaywidget.h"
#include "../datamanagement/sqldatamanagement.h"
#include <QTimer>

ReciptDisplayWidget::ReciptDisplayWidget(QWidget *parent)
    : BaseReciptDisplayWidget(parent)
    , ui(new Ui::ReciptDisplayWidget){
    ui->setupUi(this);
}

ReciptDisplayWidget::~ReciptDisplayWidget(){
    delete ui;
}

void ReciptDisplayWidget::setData(QSharedPointer<SaveableData> data){
    this->data = qSharedPointerCast<Recipt>(data);
    BaseReciptDisplayWidget::setData(data);
}

QSharedPointer<SaveableData> ReciptDisplayWidget::getData() const{
    return data;
}

void ReciptDisplayWidget::doInitialize(){

}

QPushButton *ReciptDisplayWidget::getAddItemButton() const{
    return ui->addItemButton;
}

QLineEdit *ReciptDisplayWidget::getStoreEdit() const{
    return ui->storeEdit;
}

QDateEdit *ReciptDisplayWidget::getDateEdit() const{
    return ui->dateEdit;
}

QLineEdit *ReciptDisplayWidget::getTaxesEdit() const{
    return ui->taxesEdit;
}

QLabel *ReciptDisplayWidget::getSubtotalDisplay() const{
    return ui->subtotalAmount;
}

QLabel *ReciptDisplayWidget::getTotalDisplay() const{
    return ui->totalAmount;
}

QWidget *ReciptDisplayWidget::getItemsWidget() const{
    return ui->itemsWidget;
}

QSharedPointer<Recipt> ReciptDisplayWidget::getRecipt() const{
    return data;
}

void ReciptDisplayWidget::saveData(){
    if(data->id == -1){
        SqlDataManagement::saveReceipt(data);
    } else if(data->modified){
        SqlDataManagement::updateReceipt(data);
    }
}
