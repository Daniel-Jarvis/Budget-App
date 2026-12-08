#ifndef RECURRINGRECIPTDISPLAYWIDGET_H
#define RECURRINGRECIPTDISPLAYWIDGET_H

#include "../basereciptdisplaywidget.h"
#include "../../datadisplaywidgetfactory.h"

namespace Ui {
class RecurringReciptDisplayWidget;
}

class RecurringReciptDisplayWidget : public BaseReciptDisplayWidget
{
    Q_OBJECT

public:
    explicit RecurringReciptDisplayWidget(QWidget *parent = nullptr);
    ~RecurringReciptDisplayWidget();
    void setData(QSharedPointer<SaveableData> data) override;
    QSharedPointer<SaveableData> getData() const override;
    void setEditable(const bool editable) override;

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
    void updateData() override;
    void saveData() override;

private slots:
    void updateLength();
    void updatePeriodType();

private:
    Ui::RecurringReciptDisplayWidget *ui;
    QSharedPointer<RecurringRecipt> recipt;
    RecurringRecipt editableReceipt;
};

static bool recurringReciptRegistered = [](){
    DataDisplayWidgetFactory::registerWidget(
        DataType::RecurringRecipt,
        [](QWidget* parent){ return new RecurringReciptDisplayWidget(parent); }
        );
    return true;
}();

#endif // RECURRINGRECIPTDISPLAYWIDGET_H
