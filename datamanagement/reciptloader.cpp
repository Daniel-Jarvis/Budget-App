#include "reciptloader.h"
#include "../expense/expensecategorymanager.h"
#include "../expense/expensecategorywrapper.h"
#include <QMetaEnum>

ReciptItem loadLine(const QStringList& itemData){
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

QSharedPointer<AmortizedRecipt> loadAmortizedRecipt(QTextStream &in){
    QSharedPointer<AmortizedRecipt> recipt = QSharedPointer<AmortizedRecipt>::create();
    recipt->amortizationPeriod = in.readLine();
    recipt->length = in.readLine().toInt();
    recipt->amortizationsPassed = in.readLine().toInt();

    QString line = in.readLine();
    QStringList itemData = line.split(",");
    int reciptId = itemData.at(0).toInt();
    recipt->id = reciptId;
    recipt->vendor = itemData.at(1);
    recipt->date = QDate::fromString(itemData.at(2));
    ReciptItem item = loadLine(itemData);
    recipt->items.append(item);

    while(!in.atEnd()){
        line = in.readLine();
        itemData = line.split(",");
        ReciptItem item = loadLine(itemData);
        if(item.type.name != "Taxes"){
            recipt->items.append(item);
        } else {
            recipt->tax = item;
        }
    }

    return recipt;
}

QSharedPointer<RecurringRecipt> loadRecurringRecipt(QTextStream &in){
    QSharedPointer<RecurringRecipt> recipt = QSharedPointer<RecurringRecipt>::create();
    recipt->periodType = in.readLine();
    recipt->recurrenceDelay = in.readLine().toInt();
    recipt->recurrences = in.readLine().toInt();

    QString line = in.readLine();
    QStringList itemData = line.split(",");
    int reciptId = itemData.at(0).toInt();
    recipt->id = reciptId;
    recipt->vendor = itemData.at(1);
    recipt->date = QDate::fromString(itemData.at(2));
    ReciptItem item = loadLine(itemData);
    recipt->items.append(item);

    while(!in.atEnd()){
        line = in.readLine();
        itemData = line.split(",");
        ReciptItem item = loadLine(itemData);
        if(item.type.name != "Taxes"){
            recipt->items.append(item);
        } else {
            recipt->tax = item;
        }
    }

    return recipt;
}
