#include "budgetdialog.h"
#include "ui_budgetdialog.h"
#include "expensecategorymanager.h"
#include <QMetaEnum>

BudgetDialog::BudgetDialog(QSharedPointer<Budget> budget, const QMap<ExpenseCategory, float>& expenses, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::BudgetDialog){
    ui->setupUi(this);
    this->budget = budget;
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &BudgetDialog::onAccept);

    float budgetTotal = 0;
    float expenseTotal = 0;
    for(const ExpenseCategory& category : ExpenseCategoryManager::getCategories()){
        int layoutIndex = ui->budgetLayout2->count()-1;

        BudgetDialogItem* budgetItem = new BudgetDialogItem(this);
        budgetItem->setCategory(category);
        budgetItem->setValue(budget->budgetMap[category]);
        ui->budgetLayout2->insertWidget(layoutIndex, budgetItem);
        budgetTotal += budget->budgetMap[category];
        budgetItems.append(budgetItem);
        connect(budgetItem, &BudgetDialogItem::valueUpdated, this, &BudgetDialog::updateBudgetTotal);

        BudgetDialogItem* expenseItem = new BudgetDialogItem(this);
        expenseItem->setCategory(category);
        expenseItem->setValue(expenses[category]);
        expenseItem->setEditable(false);
        ui->expensesLayout2->insertWidget(layoutIndex, expenseItem);
        expenseTotal += expenses[category];
    }
    int layoutIndex = ui->budgetLayout2->count()-1;

    BudgetDialogItem* budgetTotaltem = new BudgetDialogItem(this);
    budgetTotaltem->setName("Total");
    budgetTotaltem->setValue(budgetTotal);
    ui->budgetLayout2->insertWidget(layoutIndex, budgetTotaltem);
    this->budgetTotalItem = budgetTotaltem;

    BudgetDialogItem* expenseTotalItem = new BudgetDialogItem(this);
    expenseTotalItem->setName("Total");
    expenseTotalItem->setValue(expenseTotal);
    expenseTotalItem->setEditable(false);
    ui->expensesLayout2->insertWidget(layoutIndex, expenseTotalItem);
}

BudgetDialog::~BudgetDialog(){
    delete ui;
}

void BudgetDialog::onAccept(){
    for(int i=1; i<ui->budgetLayout2->count()-2; i++){
        BudgetDialogItem* item = qobject_cast<BudgetDialogItem*>(ui->budgetLayout2->itemAt(i)->widget());
        if(item->getValue() != 0){
            budget->budgetMap[item->getCategory()] = item->getValue();
            ExpenseCategoryManager::setCategoryInUse(item->getCategory().name);
        }
        qDebug() << item->getCategory().name;
    }
}

void BudgetDialog::updateBudgetTotal(){
    float total = 0;
    for(auto it = budgetItems.begin(); it != budgetItems.end(); it++){
        total += (*it)->getValue();
    }
    budgetTotalItem->setValue(total);
}
