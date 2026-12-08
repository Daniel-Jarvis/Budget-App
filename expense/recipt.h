#ifndef RECIPT_H
#define RECIPT_H

#include "saveabledata.h"
#include "expensecategory.h"
#include <QString>
#include <QTextStream>
#include <QList>
#include <QDate>

enum ItemStatus{
    NEW,
    UPDATED,
    DELETED,
    UNCHANGED
};

// Not all of these will be used all the time, but for average items they will be
struct ReciptItem{
    int id = -1;
    int quantity = 0;
    QString brand;
    float price = 0.0f;
    QString name;
    double size = 0.0;
    QString unit;
    ExpenseCategory type{};
    ItemStatus status = UNCHANGED;
};

struct Recipt : public SaveableData {
    int id;
    QString vendor;
    QList<ReciptItem> items;
    ReciptItem tax{};
    QDate date;
    bool modified = false;
    DataType type() override{
        return DataType::Recipt;
    }
    QString toString() override{
        QString stringRep;
        QTextStream content(&stringRep);
        for(int i=0; i<items.length(); i++){
            content << id << "," << vendor << "," << date.toString() << ",";
            content << items.at(i).quantity << "," << items.at(i).brand << "," << items.at(i).price << ","
                    << items.at(i).name << "," << items.at(i).size << "," << items.at(i).unit
                    << "," << items.at(i).type.name;
            content << "\n";
        }            content << id << "," << vendor << "," << date.toString() << ",";
        content << tax.quantity << "," << tax.brand << "," << tax.price << ","
                << tax.name << "," << tax.size << "," << tax.unit
                << "," << "Taxes";
        content << "\n";
        return stringRep;
    }
    Recipt() = default;
    Recipt(const Recipt& other) :
        id(other.id),
        vendor(other.vendor),
        items(other.items),
        tax(other.tax),
        date(other.date)
    {}
};

struct AmortizedRecipt : public Recipt{
    int length = 2;
    int amortizationsPassed = 0;
    bool isDone = false;
    QString amortizationPeriod = "Daily";
    DataType type() override{
        return DataType::AmortizedRecipt;
    }
    QString toString() override{
        QString stringRep;
        QTextStream content(&stringRep);
        content << amortizationPeriod << "\n";
        content << length << "\n";
        content << amortizationsPassed << "\n";
        content << Recipt::toString();
        return stringRep;
    }
};

struct RecurringRecipt : public Recipt{
    int recurrenceDelay = 1;
    QString periodType = "Days";
    int recurrences = 0;
    bool active = true;
    DataType type() override{
        return DataType::RecurringRecipt;
    }
    QString toString() override{
        QString stringRep;
        QTextStream content(&stringRep);
        content << periodType << "\n";
        content << recurrenceDelay << "\n";
        content << recurrences << "\n";
        content << Recipt::toString();
        return stringRep;
    }
    RecurringRecipt() = default;
    RecurringRecipt(const RecurringRecipt& other) :
        Recipt(other),
        recurrenceDelay(other.recurrenceDelay),
        recurrences(other.recurrences),
        periodType(other.periodType)
    {}
};


Q_DECLARE_METATYPE(Recipt);
Q_DECLARE_METATYPE(AmortizedRecipt);
Q_DECLARE_METATYPE(RecurringRecipt);

#endif // RECIPT_H
