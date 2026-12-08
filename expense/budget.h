#ifndef BUDGET_H
#define BUDGET_H

#include "expensecategory.h"
#include "saveabledata.h"
#include <QMap>
#include <QTextStream>

struct Budget : public SaveableData {
    int id = -1;
    int year;
    int month;
    QMap<ExpenseCategory, float> budgetMap;
    bool hasAdditionalData() override{
        return true;
    }
    DataType type() override{
        return DataType::Budget;
    }
    QString toString() override{
        QString stringRep;
        QTextStream content(&stringRep);
        for(auto [key, value] : budgetMap.asKeyValueRange()){
            content << key.name << "," << value << "\n";
        }
        return stringRep;
    }
};

Q_DECLARE_METATYPE(Budget);

#endif // BUDGET_H
