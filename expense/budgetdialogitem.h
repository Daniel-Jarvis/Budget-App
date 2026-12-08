#ifndef BUDGETDIALOGITEM_H
#define BUDGETDIALOGITEM_H

#include "expensecategory.h"
#include <QWidget>

namespace Ui {
class BudgetDialogItem;
}

class BudgetDialogItem : public QWidget
{
    Q_OBJECT

public:
    explicit BudgetDialogItem(QWidget *parent = nullptr);
    ~BudgetDialogItem();
    void setCategory(ExpenseCategory category);
    ExpenseCategory getCategory() const;
    void setValue(float value);
    float getValue() const;
    void setEditable(bool editable);
    void setName(const QString& text);

signals:
    void valueUpdated();

private slots:
    void updateValue(const QString& editedText);

private:
    Ui::BudgetDialogItem *ui;
    ExpenseCategory category;
    float value;
};

#endif // BUDGETDIALOGITEM_H
