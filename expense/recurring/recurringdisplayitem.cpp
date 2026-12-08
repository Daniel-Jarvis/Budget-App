#include "recurringdisplayitem.h"

RecurringDisplayItem::RecurringDisplayItem(QSharedPointer<RecurringRecipt> recipt, QWidget* parent)
    : QPushButton(parent), recipt(recipt) {
    float total;
    for(auto it = recipt->items.begin(); it != recipt->items.end(); it++){
        total +=it->price;
    }

    QString content;
    QTextStream stream(&content);
    stream << recipt->recurrenceDelay << " ";
    stream << recipt->periodType << ": ";
    stream << recipt->vendor;
    setText(content);
}

QSharedPointer<RecurringRecipt> RecurringDisplayItem::getRecipt() const{
    return recipt;
}

QVariant RecurringDisplayItem::getData() const{
    return QVariant::fromValue(recipt);
}
