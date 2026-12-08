#ifndef DATADISPLAYWIDGETHOLDER_H
#define DATADISPLAYWIDGETHOLDER_H

#include "saveabledata.h"
#include "datadisplaywidget.h"
#include <QWidget>
#include <QVBoxLayout>

class DataDisplayWidgetHolder : public QWidget
{
    Q_OBJECT
public:
    explicit DataDisplayWidgetHolder(QWidget *parent = nullptr);
    const bool getEditable() const;
    void setEditable(const bool editable);
    void setData(QSharedPointer<SaveableData> data);
    void setAdditionalData(QList<QVariant> additionalData);
    void clear();
    void updateData();
    void invalidate();

private:
    QVBoxLayout* vboxLayout;
    DataDisplayWidget* widget;
    bool editable;
    bool isValid = true;
    bool hasData = false;

signals:
};

#endif // DATADISPLAYWIDGETHOLDER_H
