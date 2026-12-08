#include "datadisplaywidgetholder.h"
#include "datadisplaywidgetfactory.h"

DataDisplayWidgetHolder::DataDisplayWidgetHolder( QWidget *parent)
    : QWidget{parent}, widget(nullptr){
    vboxLayout = new QVBoxLayout(this);
    vboxLayout->setContentsMargins(0, 0, 0, 0);
    setLayout(vboxLayout);
}

void DataDisplayWidgetHolder::setEditable(const bool editable){
    this->editable = editable;
    if(widget)
        widget->setEditable(editable);
}

void DataDisplayWidgetHolder::setData(QSharedPointer<SaveableData> data){
    QLayoutItem* item = vboxLayout->takeAt(0);
    hasData = true;
    if(item){
        delete item->widget();
        delete item;
    }

    widget = DataDisplayWidgetFactory::createWidget(data->type(), this);
    widget->setData(data);
    widget->setEditable(editable);
    vboxLayout->addWidget(widget);
}

void DataDisplayWidgetHolder::setAdditionalData(QList<QVariant> additionalData){
    widget->setAdditionalData(additionalData);
}

void DataDisplayWidgetHolder::clear(){
    invalidate();
    widget = nullptr;
    while(QLayoutItem* item = vboxLayout->takeAt(0)){
        delete item->widget();
        delete item;
    }
}

void DataDisplayWidgetHolder::updateData(){
    if(!isValid)
        return;
    widget->updateData();
    widget->saveData();
    widget->finalizeData();
}

void DataDisplayWidgetHolder::invalidate(){
    isValid = false;
    hasData = false;
}
