#include "budgetdisplaywidget.h"
#include "ui_budgetdisplaywidget.h"
#include "expensecategorymanager.h"
#include "recipt.h"
#include "../datamanagement/sqldatamanagement.h"

BudgetDisplayWidget::BudgetDisplayWidget(QWidget *parent)
    : DataDisplayWidget(parent)
    , ui(new Ui::BudgetDisplayWidget)
{
    ui->setupUi(this);
    ui->budgetTotalItem->setName("Total");
    ui->budgetTotalItem->setEditable(false);
    ui->expenseTotalItem->setName("Total");
    ui->expenseTotalItem->setEditable(false);
}

BudgetDisplayWidget::~BudgetDisplayWidget()
{
    delete ui;
}

void BudgetDisplayWidget::setData(QSharedPointer<SaveableData> data){
    this->data = qSharedPointerCast<Budget>(data);
    this->editingData = *(this->data);
}

QSharedPointer<SaveableData> BudgetDisplayWidget::getData() const{
    return data;
}

void BudgetDisplayWidget::setEditable(const bool editable){
    this->editable = editable;
    for(auto it = budgetItems.begin(); it != budgetItems.end(); it++){
        (*it)->setEditable(editable);
    }
}

void BudgetDisplayWidget::setAdditionalData(QList<QVariant> additionalData){
    QMap<ExpenseCategory, float> expenses;
    for(auto reciptIt = additionalData.begin(); reciptIt != additionalData.end(); reciptIt++){
        QSharedPointer<SaveableData> saveableData = (*reciptIt).value<QSharedPointer<SaveableData>>();
        QSharedPointer<Recipt> recipt = qSharedPointerDynamicCast<Recipt>(saveableData);
        for(auto itemIt = recipt->items.begin(); itemIt != recipt->items.end(); itemIt++){
            expenses[(*itemIt).type] += (*itemIt).price;
        }
        expenses[recipt->tax.type] += recipt->tax.price;
    }

    float budgetTotal = 0;
    float expenseTotal = 0;
    for(const ExpenseCategory& category : ExpenseCategoryManager::getCategories()){
        BudgetDialogItem* budgetItem = new BudgetDialogItem(this);
        budgetItem->setCategory(category);
        budgetItem->setValue(data->budgetMap[category]);
        budgetItem->setEditable(editable);
        ui->budgetContent->layout()->addWidget(budgetItem);
        budgetTotal += data->budgetMap[category];
        budgetItems.append(budgetItem);
        connect(budgetItem, &BudgetDialogItem::valueUpdated, this, &BudgetDisplayWidget::updateBudgetTotal);
        connect(budgetItem, &BudgetDialogItem::valueUpdated, this, &BudgetDisplayWidget::budgetValueUpdated);

        BudgetDialogItem* expenseItem = new BudgetDialogItem(this);
        expenseItem->setCategory(category);
        expenseItem->setValue(expenses[category]);
        expenseItem->setEditable(false);
        ui->expensesContent->layout()->addWidget(expenseItem);
        expenseTotal += expenses[category];
    }

    ui->budgetTotalItem->setValue(budgetTotal);
    ui->expenseTotalItem->setValue(expenseTotal);
}

void BudgetDisplayWidget::updateData(){
    for(auto it = editingData.budgetMap.keyBegin(); it != editingData.budgetMap.keyEnd(); it++){
        data->budgetMap[*it] = editingData.budgetMap[*it];
    }
}

void BudgetDisplayWidget::saveData(){
    //TODO: sql save
}

void BudgetDisplayWidget::updateBudgetTotal(){
        float total = 0;
        for(auto it = budgetItems.begin(); it != budgetItems.end(); it++){
            total += (*it)->getValue();
        }
        ui->budgetTotalItem->setValue(total);
}

void BudgetDisplayWidget::budgetValueUpdated(){
    BudgetDialogItem* item = qobject_cast<BudgetDialogItem*>(sender());
    editingData.budgetMap[item->getCategory()] = item->getValue();
}
