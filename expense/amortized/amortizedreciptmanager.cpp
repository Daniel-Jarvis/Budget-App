#include "amortizedreciptmanager.h"
#include "../../datamanagement/datamanagement.h"
#include "../../datamanagement/sqldatamanagement.h"

AmortizedReciptManager::AmortizedReciptManager() {
    recipts = SqlDataManagement::getAmortizedRecipts(true);
    // recipts = DataManagement::getActiveAmortizedRecipts();
}

void AmortizedReciptManager::save(){
    get().saveImpl();
}

QList<QSharedPointer<AmortizedRecipt>>& AmortizedReciptManager::getRecipts(){
    return get().getReciptsImpl();
}

QList<QSharedPointer<AmortizedRecipt>>& AmortizedReciptManager::getHistoricRecipts(){
    return get().getHistoricReciptsImpl();
}

void AmortizedReciptManager::loadHistoricRecipts(){
    get().loadHistoricReciptsImpl();
}

void AmortizedReciptManager::addRecipt(const QSharedPointer<AmortizedRecipt>& recipt){
    get().addReciptImpl(recipt);
}

void AmortizedReciptManager::makeHistoric(const QSharedPointer<AmortizedRecipt>& recipt){
    get().makeHistoricImpl(recipt);
}

QDate AmortizedReciptManager::addDate(const QString &amortizationPeriod, const QDate &date, const int amount){
    if(amortizationPeriod == "Daily"){
        return date.addDays(amount);
    } else if(amortizationPeriod == "Monthly"){
        return date.addMonths(amount);
    } else if(amortizationPeriod == "Yearly"){
        return date.addYears(amount);
    }
    return date;
}

QSharedPointer<Recipt> AmortizedReciptManager::createNewRecipt(const QSharedPointer<AmortizedRecipt>& amortizedRecipt, const QDate &date){
    QSharedPointer<Recipt> newRecipt = QSharedPointer<Recipt>::create();
    newRecipt->date = date;
    newRecipt->id = rand();
    newRecipt->vendor = amortizedRecipt->vendor + "(Amortized)";
    newRecipt->items.reserve(amortizedRecipt->items.size());
    for(auto amortizedItem = amortizedRecipt->items.begin(); amortizedItem != amortizedRecipt->items.end(); amortizedItem++){
        ReciptItem newItem;
        newItem.quantity = amortizedItem->quantity;
        newItem.brand = amortizedItem->brand;
        newItem.name = amortizedItem->name;
        newItem.type = amortizedItem->type;
        newItem.size = amortizedItem->size;
        newItem.unit = amortizedItem->unit;
        newItem.price = std::round((amortizedItem->price / amortizedRecipt->length) * 100) / 100;
        newRecipt->items.append(newItem);
    }
    return newRecipt;
}

void AmortizedReciptManager::updateReceipt(const QSharedPointer<AmortizedRecipt> &amortizedRecipt){
    get().updateReceiptImpl(amortizedRecipt);
}

AmortizedReciptManager& AmortizedReciptManager::get(){
    static AmortizedReciptManager instance;
    return instance;
}

void AmortizedReciptManager::saveImpl() const{
    for(auto it = recipts.begin(); it != recipts.end(); it++){
        auto recipt = *it;
        DataManagement::saveActiveAmortizedRecipt(recipt);
    }

    for(auto it = justHistoricRecipts.begin(); it != justHistoricRecipts.end(); it++){
        auto recipt = *it;
        DataManagement::removeActiveAmortizedRecipt(recipt);
        DataManagement::saveHistoricAmortizedRecipt(recipt);
    }
}

QList<QSharedPointer<AmortizedRecipt>>& AmortizedReciptManager::getReciptsImpl(){
    return recipts;
}

QList<QSharedPointer<AmortizedRecipt>>& AmortizedReciptManager::getHistoricReciptsImpl(){
    return historicRecipts;
}

void AmortizedReciptManager::loadHistoricReciptsImpl(){
    if(loadedHistoricRecipts)
        return;
    loadedHistoricRecipts = true;
    // historicRecipts.append(DataManagement::getHistoricAmortizedRecipts());
    historicRecipts.append(SqlDataManagement::getAmortizedRecipts(false));
}

void AmortizedReciptManager::addReciptImpl(const QSharedPointer<AmortizedRecipt>& recipt){
    recipts.append(recipt);
    // SqlDataManagement::saveAmortizedRecipt(recipt);
}

void AmortizedReciptManager::makeHistoricImpl(const QSharedPointer<AmortizedRecipt>& recipt) {

    //deep copy to test
    // QSharedPointer<AmortizedRecipt> historic = QSharedPointer<AmortizedRecipt>::create();
    // historic->vendor = recipt->vendor;
    // historic->amortizationPeriod = recipt->amortizationPeriod;
    // historic->length = recipt->length;
    // historic->amortizationsPassed = recipt->length;
    // historic->isDone = true;
    // historic->date = recipt->date;
    // historic->id = recipt->id;
    // historic->items.reserve(recipt->items.count());
    // for(auto it = recipt->items.begin(); it != recipt->items.end(); it++){
    //     ReciptItem newItem;
    //     newItem.brand = it->brand;
    //     newItem.name = it->name;
    //     newItem.price = it->price;
    //     newItem.quantity = it->quantity;
    //     newItem.size = it->size;
    //     newItem.type = it->type;
    //     newItem.unit = it->unit;
    //     historic->items.append(newItem);
    // }
    recipts.removeOne(recipt);
    justHistoricRecipts.append(recipt);
    historicRecipts.append(recipt);
    recipt->isDone = true;
    SqlDataManagement::updateAmortizedReceipt(recipt);
}

void AmortizedReciptManager::updateReceiptImpl(const QSharedPointer<AmortizedRecipt> &amortizedRecipt) const{
    SqlDataManagement::updateAmortizedReceipt(amortizedRecipt);
}
