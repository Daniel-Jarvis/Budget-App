#ifndef DATADISPLAYWIDGETFACTORY_H
#define DATADISPLAYWIDGETFACTORY_H

#include "datadisplaywidget.h"
#include "saveabledata.h"
class DataDisplayWidgetFactory
{
public:
    using Creator = std::function<DataDisplayWidget*(QWidget*)>;
    static void registerWidget(DataType type, Creator creator);
    static DataDisplayWidget* createWidget(DataType type, QWidget* parent = nullptr);

private:
    DataDisplayWidgetFactory();
    DataDisplayWidgetFactory(const DataDisplayWidgetFactory& other) = delete;
    DataDisplayWidgetFactory& operator=(const DataDisplayWidgetFactory&) = delete;
    static QHash<DataType, Creator>& registry();
};

#endif // DATADISPLAYWIDGETFACTORY_H
