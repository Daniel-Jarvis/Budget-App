#include "datadisplaywidget.h"

DataDisplayWidget::DataDisplayWidget(QWidget *parent)
    : QWidget{parent}, editable(true){
}

const bool DataDisplayWidget::getEditable() const{
    return editable;
}
