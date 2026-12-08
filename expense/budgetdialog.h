#ifndef BUDGETDIALOG_H
#define BUDGETDIALOG_H

#include "budget.h"
#include "expensecategory.h"
#include "budgetdialogitem.h"
#include <QDialog>
#include <QMap>

namespace Ui {
class BudgetDialog;
}

class BudgetDialog : public QDialog
{
    Q_OBJECT

public:
    explicit BudgetDialog(QSharedPointer<Budget> budget, const QMap<ExpenseCategory, float>& expenses, QWidget *parent = nullptr);
    ~BudgetDialog();

private slots:
    void onAccept();
    void updateBudgetTotal();

private:
    Ui::BudgetDialog *ui;
    QSharedPointer<Budget> budget;
    BudgetDialogItem* budgetTotalItem;
    QList<BudgetDialogItem*> budgetItems;
};

#endif // BUDGETDIALOG_H
