#include "expensepane.h"
#include "budget.h"
#include "expensecategorywrapper.h"
#include "recipt.h"
#include "expensecategorymanager.h"
#include "../dataeditdialog.h"
#include "../datamanagement/sqldatamanagement.h"
#include <QSharedPointer>
#include <cstdlib>
#include <ctime>
#include <QMetaEnum>

ExpensePane::ExpensePane(QWidget *parent) : CategoryPane(parent) {
    srand(time(0));
}

void ExpensePane::setupData(){

    //load data from the last 2 months
    QDate currentDate = QDate::currentDate();
    loadData(currentDate);
    loadData(currentDate.addMonths(-1));
    loadedDate = currentDate.addMonths(-1);
}

void ExpensePane::loadData(const QDate date){
    qInfo() << "Loading expense data for " << date;

    //Need to add the year and month items here or else all recipts will be double added by the addRecipt function
    YearWidget* yearItem;
    if(!hasYear(date.year()))
        yearItem = addYear(date.year());
    else
        yearItem = getYearItem(date.year());

    if(!yearItem->hasMonth(date.month()))
        CategoryPane::addMonth(date.year(), date.month());
    QLocale locale;
    auto receipts = SqlDataManagement::getReceipts(date.year(), locale.monthName(date.month()));
    for(auto it = receipts.cbegin(); it != receipts.cend(); it++){
        addRecipt(*it);
    }
}

void ExpensePane::deleteDay(DayWidget *dayWidget){
    QSharedPointer<SaveableData> saveableData = dayWidget->getData().value<QSharedPointer<SaveableData>>();
    QSharedPointer<Recipt> data = qSharedPointerCast<Recipt>(saveableData);
    SqlDataManagement::removeReceipt(data->id);
    CategoryPane::deleteDay(dayWidget);
}

ReciptItem ExpensePane::loadLine(const QStringList& itemData){
    ReciptItem item;
    item.quantity = itemData.at(3).toInt();
    item.brand = itemData.at(4);
    item.price = itemData.at(5).toFloat();
    item.name = itemData.at(6);
    item.size = itemData.at(7).toDouble();
    item.unit = itemData.at(8);
    if(itemData.at(9).length() == 1){
        ExpenseCategoryWrapper::ExpenseCategory tmp = static_cast<ExpenseCategoryWrapper::ExpenseCategory>(itemData.at(9).toInt());
        QMetaEnum metaEnum = QMetaEnum::fromType<ExpenseCategoryWrapper::ExpenseCategory>();
        item.type = ExpenseCategoryManager::getCategory(metaEnum.valueToKey(tmp));
    } else {
        item.type = ExpenseCategoryManager::getCategory(itemData.at(9));
    }
    return item;
}

bool ExpensePane::validateRecipt(const QSharedPointer<Recipt> recipt) const{
    bool valid = recipt->items.size() > 0 && !recipt->vendor.isEmpty();
    if(!valid)
        return false;

    for(auto it = recipt->items.begin(); it != recipt->items.end(); it++){
        if((*it).type.name == "Null")
            return false;
    }
    return true;
}

void ExpensePane::setupBehaviour(){
    connect(getAddButton(), &QPushButton::clicked, this, &ExpensePane::createNewRecipt);
}

QString ExpensePane::dataFileName(){
    return "expenses.csv";
}

QString ExpensePane::monthDataFileName(){
    return "budget.csv";
}

QVariant ExpensePane::loadMonthData(const int year, const int month){

    QLocale locale;
    QSharedPointer<Budget> budget = SqlDataManagement::getBudget(year, locale.monthName(month));

    QSharedPointer<SaveableData> storeableData = qSharedPointerCast<SaveableData>(budget);
    QVariant::fromValue(storeableData);
    return QVariant::fromValue(storeableData);

}

void ExpensePane::createNewRecipt(){
    QSharedPointer<Recipt> reciptData = QSharedPointer<Recipt>::create();
    reciptData->date = QDate::currentDate();
    DataEditDialog dlg(reciptData);
    if(dlg.exec() == QDialog::Accepted && validateRecipt(reciptData)){
        qInfo() << "created new recipt";
        addRecipt(reciptData);
        SqlDataManagement::saveReceipt(reciptData);
    }
}

void ExpensePane::addRecipt(const QSharedPointer<Recipt> reciptData){

    YearWidget* yearItem;
    if(!hasYear(reciptData->date.year()))
        yearItem = addYear(reciptData->date.year());
    else
        yearItem = getYearItem(reciptData->date.year());

    MonthWidget* monthItem;
    if(!yearItem->hasMonth(reciptData->date.month())){
        monthItem = CategoryPane::addMonth(reciptData->date.year(), reciptData->date.month());
        loadData(reciptData->date);
    } else
        monthItem = yearItem->getMonth(reciptData->date.month());

    QString title = reciptData->date.toString("dd") + " " + reciptData->vendor;
    QSharedPointer<SaveableData> storedData = reciptData;
    monthItem->addChild(title, QVariant::fromValue(storedData));
}
