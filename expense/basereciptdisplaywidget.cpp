#include "basereciptdisplaywidget.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QTimer>

BaseReciptDisplayWidget::BaseReciptDisplayWidget(QWidget *parent)
    : DataDisplayWidget(parent) {
    QTimer::singleShot(0, this, [=]{initialize();});
}

BaseReciptDisplayWidget::~BaseReciptDisplayWidget(){

}

void BaseReciptDisplayWidget::setData(QSharedPointer<SaveableData> data){
    QSharedPointer<Recipt> temp = qSharedPointerCast<Recipt>(data);
    this->editingReceiptData = *temp;

    if(!getRecipt()->vendor.isEmpty()){
        getStoreEdit()->setReadOnly(true);
        getDateEdit()->setReadOnly(true);
    }

    getStoreEdit()->setText(getRecipt()->vendor);
    getDateEdit()->setDate(getRecipt()->date);
    for(int i=0; i<getRecipt()->items.size(); i++){
        addReciptItem(getRecipt()->items.at(i));
    }
    getTaxesEdit()->setText(QString::number(getRecipt()->tax.price, 'f', 2));

    updateSubtotal();

}

void BaseReciptDisplayWidget::setEditable(const bool editable){
    getStoreEdit()->setReadOnly(!editable);
    getDateEdit()->setReadOnly(!editable);
    getTaxesEdit()->setReadOnly(!editable);

    this->editable = editable;
    getAddItemButton()->setVisible(editable);
    for(auto it = items.begin(); it != items.end(); it++){
        (*it)->setEditable(editable);
    }
}

void BaseReciptDisplayWidget::addReciptItem(const ReciptItem &reciptItem){
    ReciptDialogItem* itemWidget = new ReciptDialogItem(reciptItem, this);
    connect(itemWidget, &ReciptDialogItem::updated, this, &BaseReciptDisplayWidget::updatedReciptItem);
    connect(itemWidget, &ReciptDialogItem::priceUpdated, this, &BaseReciptDisplayWidget::updateSubtotal);
    connect(itemWidget, &ReciptDialogItem::removeItem, this, &BaseReciptDisplayWidget::removeReciptItem);
    itemWidget->setEditable(editable);
    items.append(itemWidget);

    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(getItemsWidget()->layout());
    setUpdatesEnabled(false);

    while(QLayoutItem* layoutItem = layout->takeAt(0)){
        delete layoutItem;
    }

    for(auto it = items.begin(); it != items.end(); it++){
        layout->addWidget(*it);
    }
    layout->addStretch(1);

    setUpdatesEnabled(true);
}

void BaseReciptDisplayWidget::updateStore(){
    this->editingReceiptData.modified = true;
    this->editingReceiptData.vendor = getStoreEdit()->text();
    // getRecipt()->vendor = getStoreEdit()->text();
}

void BaseReciptDisplayWidget::updateDate(){
    this->editingReceiptData.modified = true;
    this->editingReceiptData.date = getDateEdit()->date();
    // getRecipt()->date = getDateEdit()->date();
}

void BaseReciptDisplayWidget::updateTaxes(){
    this->editingReceiptData.modified = true;
    bool valid;
    float taxes = getTaxesEdit()->text().toFloat(&valid);
    if(valid && !getTaxesEdit()->text().isEmpty()){
        this->editingReceiptData.tax.price = taxes;
        // getRecipt()->tax.price = taxes;
        updateTotal();
    } else {
        getTaxesEdit()->setText(QString::number(getRecipt()->tax.price, 'f', 2));
    }
}

void BaseReciptDisplayWidget::updatedReciptItem(ReciptItem newItem){
    this->editingReceiptData.modified = true;
    ReciptDialogItem* widget = qobject_cast<ReciptDialogItem*>(sender());
    int index = items.indexOf(widget);
    if(newItem.status == ItemStatus::UNCHANGED){
        newItem.status = ItemStatus::UPDATED;
        widget->setItemStatus(ItemStatus::UPDATED);
    }
    this->editingReceiptData.items[index] = newItem;
}

void BaseReciptDisplayWidget::removeReciptItem(){
    this->editingReceiptData.modified = true;
    ReciptDialogItem* item = qobject_cast<ReciptDialogItem*>(sender());
    int index = items.indexOf(item);
    items.remove(index);
    if(this->editingReceiptData.items[index].status == ItemStatus::NEW){
        this->editingReceiptData.items.remove(index);
    } else {
        this->editingReceiptData.items[index].status = ItemStatus::DELETED;
    }
    delete item;

    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(getItemsWidget()->layout());
    setUpdatesEnabled(false);

    while(QLayoutItem* layoutItem = layout->takeAt(0)){
        delete layoutItem;
    }

    for(auto it = items.begin(); it != items.end(); it++){
        layout->addWidget(*it);
    }
    layout->addStretch(1);

    updateSubtotal();
    setUpdatesEnabled(true);

}

void BaseReciptDisplayWidget::updateSubtotal(){
    float subtotal = 0;
    for(auto it = this->editingReceiptData.items.begin(); it != this->editingReceiptData.items.end(); it++){
        subtotal += (*it).price;
    }
    getSubtotalDisplay()->setText(QString::number(subtotal, 'f', 2));
    updateTotal();
}

void BaseReciptDisplayWidget::updateTotal(){
    float total = getSubtotalDisplay()->text().toFloat();
    total += this->editingReceiptData.tax.price;
    getTotalDisplay()->setText(QString::number(total, 'f', 2));
}

void BaseReciptDisplayWidget::createReciptItem(){
    this->editingReceiptData.modified = true;
    ReciptItem item;
    item.brand = "";
    item.name = "";
    item.price = 0;
    item.quantity = 0;
    item.size = 0;
    item.unit = "";
    this->editingReceiptData.items.append(item);
    item.status = ItemStatus::NEW;

    addReciptItem(item);
}

void BaseReciptDisplayWidget::initialize(){
    connect(getAddItemButton(), &QPushButton::clicked, this, &BaseReciptDisplayWidget::createReciptItem);
    connect(getTaxesEdit(), &QLineEdit::textEdited, this, &BaseReciptDisplayWidget::updateTaxes);
    connect(getDateEdit(), &QDateEdit::userDateChanged, this, &BaseReciptDisplayWidget::updateDate);
    connect(getStoreEdit(), &QLineEdit::textEdited, this, &BaseReciptDisplayWidget::updateStore);

    doInitialize();
}

void BaseReciptDisplayWidget::updateData(){
    getRecipt()->vendor = this->editingReceiptData.vendor;
    getRecipt()->date = this->editingReceiptData.date;
    getRecipt()->tax.price = this->editingReceiptData.tax.price;
    getRecipt()->items = this->editingReceiptData.items;
    getRecipt()->modified = this->editingReceiptData.modified;

    //I think this is right.
}

void BaseReciptDisplayWidget::finalizeData(){
    int newitems = 0;
    int unchangedItems = 0;
    int deletedItems = 0;
    int modifiedItems = 0;
    for(auto it = getRecipt()->items.begin(); it != getRecipt()->items.end(); it++){
        switch((*it).status){
            case ItemStatus::DELETED:
                deletedItems++;
                break;
            case ItemStatus::NEW:
                newitems++;
                break;
            case ItemStatus::UNCHANGED:
                unchangedItems++;
                break;
            case ItemStatus::UPDATED:
                modifiedItems++;
                break;
        }
    }
    qInfo() << "Receipt Updated: unchanged(" << unchangedItems << ") modified(" << modifiedItems << ") new(" << newitems << ") deleted(" << deletedItems << ")";
    getRecipt()->items.removeIf([](ReciptItem item){
        return item.status == ItemStatus::DELETED;
    });
    for(auto it = getRecipt()->items.begin(); it != getRecipt()->items.end(); it++){
        (*it).status = ItemStatus::UNCHANGED;
    }
}
