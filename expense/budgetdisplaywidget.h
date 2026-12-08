#ifndef BUDGETDISPLAYWIDGET_H
#define BUDGETDISPLAYWIDGET_H

#include "../datadisplaywidget.h"
#include "../datadisplaywidgetfactory.h"
#include "budget.h"
#include "budgetdialogitem.h"
#include <QWidget>

namespace Ui {
class BudgetDisplayWidget;
}

class BudgetDisplayWidget : public DataDisplayWidget
{
    Q_OBJECT

public:
    explicit BudgetDisplayWidget(QWidget *parent = nullptr);
    ~BudgetDisplayWidget();
    void setData(QSharedPointer<SaveableData> data) override;
    QSharedPointer<SaveableData> getData() const override;
    void setEditable(const bool editable) override;
    void setAdditionalData(QList<QVariant> additionalData) override;
    void updateData() override;
    void saveData() override;

private slots:
    void updateBudgetTotal();
    void budgetValueUpdated();

private:
    Ui::BudgetDisplayWidget *ui;
    QSharedPointer<Budget> data;
    Budget editingData;
    QList<BudgetDialogItem*> budgetItems;
};

static bool budgetRegistered = [](){
    DataDisplayWidgetFactory::registerWidget(
        DataType::Budget,
        [](QWidget* parent){ return new BudgetDisplayWidget(parent); }
        );
    return true;
}();

#endif // BUDGETDISPLAYWIDGET_H
