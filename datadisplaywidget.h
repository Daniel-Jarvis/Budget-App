#ifndef DATADISPLAYWIDGET_H
#define DATADISPLAYWIDGET_H

#include "saveabledata.h"
#include <QWidget>

class DataDisplayWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DataDisplayWidget(QWidget *parent = nullptr);
    virtual void setData(QSharedPointer<SaveableData> data) = 0;
    virtual QSharedPointer<SaveableData> getData() const = 0;
    virtual void setEditable(const bool editable) = 0;
    const bool getEditable() const;
    virtual void setAdditionalData(QList<QVariant> additionalData) {};
    virtual void updateData() = 0;
    virtual void saveData() = 0;
    virtual void finalizeData() {};

protected:
    bool editable;

};

#endif // DATADISPLAYWIDGET_H


// each child of this class must register at the factory

// static bool registered = [](){
//     DisplayWidgetFactory::registerWidget(
//         DataType::Text,
//         [](QWidget* parent){ return new TextDisplayWidget(parent); }
//         );
//     return true;
// }();
