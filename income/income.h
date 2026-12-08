#ifndef INCOME_H
#define INCOME_H

#include "../saveabledata.h"
#include <QTextStream>
#include <QDate>

struct Income : public SaveableData{
    int id = -1;
    QString source;
    float amount = 0;
    QDate date;
    DataType type() override{
        return DataType::Income;
    }
    QString toString() override{
        QString stringRep;
        QTextStream content(&stringRep);
        content << date.toString() << "," << source << "," << QString::number(amount, 'f', 2) << "\n";
        return stringRep;
    }
};

#endif // INCOME_H
