#include "recurringreciptmanager.h"
#include "../../datamanagement/datamanagement.h"
#include "../../datamanagement/sqldatamanagement.h"

void RecurringReciptManager::save(){
    get().saveImpl();
}

QList<QSharedPointer<RecurringRecipt> > RecurringReciptManager::getRecipts(){
    return get().getReciptsImpl();
}

void RecurringReciptManager::addRecipt(const QSharedPointer<RecurringRecipt> recipt){
    get().addReciptImpl(recipt);
}

QDate RecurringReciptManager::addDate(const QSharedPointer<RecurringRecipt> recipt, const QDate &date, const int amount){
    if(recipt->periodType == "Days"){
        return date.addDays(recipt->recurrenceDelay * amount);
    } else if(recipt->periodType == "Months"){
        return date.addMonths(recipt->recurrenceDelay * amount);
    } else if(recipt->periodType == "Years"){
        return date.addYears(recipt->recurrenceDelay * amount);
    }
    return date;
}

QSharedPointer<Recipt> RecurringReciptManager::createNewRecipt(const QSharedPointer<RecurringRecipt> recurringRecipt, const QDate &date){
    QSharedPointer<Recipt> newRecipt = QSharedPointer<Recipt>::create();
    newRecipt->date = date;
    newRecipt->id = rand();
    newRecipt->vendor = recurringRecipt->vendor;
    newRecipt->items.reserve(recurringRecipt->items.size());
    for(auto recurringItem = recurringRecipt->items.begin(); recurringItem != recurringRecipt->items.end(); recurringItem++){
        ReciptItem newItem;
        newItem.quantity = recurringItem->quantity;
        newItem.brand = recurringItem->brand;
        newItem.name = recurringItem->name;
        newItem.type = recurringItem->type;
        newItem.size = recurringItem->size;
        newItem.unit = recurringItem->unit;
        newItem.price = recurringItem->price;
        newRecipt->items.append(newItem);
    }
    return newRecipt;
}

void RecurringReciptManager::updateRecipt(const QSharedPointer<RecurringRecipt> recurringRecipt){
    get().updateReciptImpl(recurringRecipt);
}

RecurringReciptManager::RecurringReciptManager() {
    recipts = SqlDataManagement::getRecurringRecipts();
    // recipts = DataManagement::getRecurringRecipts();
}

RecurringReciptManager &RecurringReciptManager::get(){
    static RecurringReciptManager instance;
    return instance;
}

void RecurringReciptManager::saveImpl() const{
    for(auto it = recipts.begin(); it != recipts.end(); it++){
        auto recipt = *it;
        DataManagement::saveRecurringRecipt(recipt);
    }
}

QList<QSharedPointer<RecurringRecipt> > RecurringReciptManager::getReciptsImpl() const{
    return recipts;
}

void RecurringReciptManager::addReciptImpl(const QSharedPointer<RecurringRecipt> recipt){
    recipts.append(recipt);
    // SqlDataManagement::saveRecurringRecipt(recipt);
}

void RecurringReciptManager::updateReciptImpl(const QSharedPointer<RecurringRecipt> recurringRecipt) const{
    SqlDataManagement::updateRecurringReceipt(recurringRecipt);
}
