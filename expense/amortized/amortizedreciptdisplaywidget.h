#ifndef AMORTIZEDRECIPTDISPLAYWIDGET_H
#define AMORTIZEDRECIPTDISPLAYWIDGET_H

#include "../recipt.h"
#include "../basereciptdisplaywidget.h"
#include "../../datadisplaywidgetfactory.h"

namespace Ui {
class AmortizedReciptDisplayWidget;
}

class AmortizedReciptDisplayWidget : public BaseReciptDisplayWidget
{
    Q_OBJECT

public:
    explicit AmortizedReciptDisplayWidget(QWidget *parent = nullptr);
    ~AmortizedReciptDisplayWidget();
    void setData(QSharedPointer<SaveableData> data) override;
    QSharedPointer<SaveableData> getData() const override;
    void setEditable(const bool editable) override;
    void updateData() override;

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

private slots:
    void updateLength();
    void updatePeriodType();

private:
    Ui::AmortizedReciptDisplayWidget *ui;
    QSharedPointer<AmortizedRecipt> recipt;
    AmortizedRecipt editableReceipt;
};

static bool ammortizedReciptRegistered = [](){
    DataDisplayWidgetFactory::registerWidget(
        DataType::AmortizedRecipt,
        [](QWidget* parent){ return new AmortizedReciptDisplayWidget(parent); }
        );
    return true;
}();

#endif // AMORTIZEDRECIPTDISPLAYWIDGET_H
