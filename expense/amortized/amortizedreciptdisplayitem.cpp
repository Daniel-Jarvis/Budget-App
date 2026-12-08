#include "amortizedreciptdisplayitem.h"
#include <QTextStream>

AmortizedDisplayItem::AmortizedDisplayItem(QSharedPointer<AmortizedRecipt> recipt, QWidget* parent)
    : QPushButton(parent), recipt(recipt) {
    float total;
    for(auto it = recipt->items.begin(); it != recipt->items.end(); it++){
        total +=it->price;
    }
    float paid = recipt->amortizationsPassed * (total / recipt->length);

    QString content;
    QTextStream stream(&content);
    stream << recipt->vendor;
    stream << ": ($";
    stream << QString::number(paid, 'f', 2);
    stream << " / $";
    stream << QString::number(total, 'f', 2);
    stream << ")";
    setText(content);
}

QSharedPointer<AmortizedRecipt> AmortizedDisplayItem::getRecipt() const{
    return recipt;
}

QVariant AmortizedDisplayItem::getData() const{
    return QVariant::fromValue(recipt);
}
