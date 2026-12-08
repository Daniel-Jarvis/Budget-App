#ifndef RECIPTDISPLAYWIDGET_H
#define RECIPTDISPLAYWIDGET_H

#include "recipt.h"
#include "basereciptdisplaywidget.h"
#include "../datadisplaywidgetfactory.h"
#include <QWidget>


namespace Ui {
class ReciptDisplayWidget;
}

class ReciptDisplayWidget : public BaseReciptDisplayWidget
{
    Q_OBJECT

public:
    explicit ReciptDisplayWidget(QWidget *parent = nullptr);
    ~ReciptDisplayWidget();
    void setData(QSharedPointer<SaveableData> data) override;
    QSharedPointer<SaveableData> getData() const override;

protected:
    void doInitialize() override;
    QPushButton* getAddItemButton() const override;
    QLineEdit* getStoreEdit() const override;
    QDateEdit* getDateEdit() const override;
    QLineEdit* getTaxesEdit() const override;
    QLabel* getSubtotalDisplay() const override;
    QLabel* getTotalDisplay() const override;
    QWidget* getItemsWidget() const override;
    QSharedPointer<Recipt> getRecipt() const override;
    void saveData() override;

private:
    Ui::ReciptDisplayWidget *ui;
    QSharedPointer<Recipt> data;
};

static bool reciptRegistered = [](){
    DataDisplayWidgetFactory::registerWidget(
        DataType::Recipt,
        [](QWidget* parent){ return new ReciptDisplayWidget(parent); }
        );
    return true;
}();

#endif // RECIPTDISPLAYWIDGET_H
