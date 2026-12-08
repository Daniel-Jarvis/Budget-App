#include "datadisplaywidgetfactory.h"

void DataDisplayWidgetFactory::registerWidget(DataType type, Creator creator){
    registry()[type] = creator;
}

DataDisplayWidget *DataDisplayWidgetFactory::createWidget(DataType type, QWidget *parent){
    return registry().value(type)(parent);
}

DataDisplayWidgetFactory::DataDisplayWidgetFactory() {}

QHash<DataType, DataDisplayWidgetFactory::Creator> &DataDisplayWidgetFactory::registry(){
    static QHash<DataType, DataDisplayWidgetFactory::Creator> instance;
    return instance;
}
