#include "incomepane.h"
#include "../dataeditdialog.h"
#include "../datamanagement/sqldatamanagement.h"

IncomePane::IncomePane(QWidget *parent) : CategoryPane(parent) {
}

void IncomePane::addIncome(QSharedPointer<Income> income){

    YearWidget* yearItem;
    if(!hasYear(income->date.year()))
        yearItem = addYear(income->date.year());
    else
        yearItem = getYearItem(income->date.year());

    MonthWidget* monthItem;
    if(!yearItem->hasMonth(income->date.month())){
        monthItem = CategoryPane::addMonth(income->date.year(), income->date.month());
        loadData(income->date);
    } else
        monthItem = yearItem->getMonth(income->date.month());

    QString title = income->date.toString("dd") + " " + income->source;
    QSharedPointer<SaveableData> storedData = income;
    monthItem->addChild(title, QVariant::fromValue(storedData));

}

void IncomePane::setupData(){
    //TODO: load data here
    QDate currentDate = QDate::currentDate();
    loadData(currentDate);
    loadData(currentDate.addMonths(-1));
    loadedDate = currentDate.addMonths(-1);
}

void IncomePane::setupBehaviour(){
    connect(getAddButton(), &QPushButton::clicked, this, &IncomePane::createNewIncome);
}

QString IncomePane::dataFileName(){
    return "income.csv";
}

QString IncomePane::monthDataFileName(){
    return "";
}

QVariant IncomePane::loadMonthData(const int year, const int month){
    return QVariant();
}

void IncomePane::createNewIncome(){
    QSharedPointer<Income> incomeData = QSharedPointer<Income>::create();
    incomeData->date = QDate::currentDate();
    DataEditDialog dlg(incomeData);
    if(dlg.exec() == QDialog::Accepted && validateIncome(incomeData)){
        qInfo() << "created new income";
        addIncome(incomeData);
    }
}

bool IncomePane::validateIncome(const QSharedPointer<Income> income) const{
    return true;
}

void IncomePane::loadData(const QDate date){

    //Need to add the year and month items here or else all recipts will be double added by the addRecipt function
    YearWidget* yearItem;
    if(!hasYear(date.year()))
        yearItem = addYear(date.year());
    else
        yearItem = getYearItem(date.year());

    if(!yearItem->hasMonth(date.month()))
        CategoryPane::addMonth(date.year(), date.month());

    QLocale locale;
    auto incomes = SqlDataManagement::getIncomes(date.year(), locale.monthName(date.month()));
    for(auto it = incomes.cbegin(); it != incomes.cend(); it++){
        addIncome(*it);
    }
}
