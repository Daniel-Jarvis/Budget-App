#ifndef INCOMEDISPLAYWIDGET_H
#define INCOMEDISPLAYWIDGET_H

#include "../datadisplaywidgetfactory.h"
#include "income.h"
#include <QWidget>

namespace Ui {
class IncomeDisplayWidget;
}

class IncomeDisplayWidget : public DataDisplayWidget
{
    Q_OBJECT

public:
    explicit IncomeDisplayWidget(QWidget *parent = nullptr);
    ~IncomeDisplayWidget();
    void setData(QSharedPointer<SaveableData> data) override;
    QSharedPointer<SaveableData> getData() const override;
    void setEditable(const bool editable) override;
    void updateData() override;
    void saveData() override;

private slots:
    void updateDate();
    void updateFrom();
    void updateAmount();

private:
    Ui::IncomeDisplayWidget *ui;
    QSharedPointer<Income> income;
    Income editableIncome;
};

static bool imcomeRegistered = [](){
    DataDisplayWidgetFactory::registerWidget(
        DataType::Income,
        [](QWidget* parent){ return new IncomeDisplayWidget(parent); }
        );
    return true;
}();

#endif // INCOMEDISPLAYWIDGET_H
