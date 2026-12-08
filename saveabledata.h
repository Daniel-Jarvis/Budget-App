#ifndef SAVEABLEDATA_H
#define SAVEABLEDATA_H
#include <QString>
#include <qsharedpointer.h>

enum class DataType{
    None,
    Budget,
    Recipt,
    AmortizedRecipt,
    RecurringRecipt,
    Income
};

struct SaveableData{
    virtual bool hasAdditionalData(){
        return false;
    }
    virtual DataType type() {
        return DataType::None;
    }
    virtual QString toString(){
        return "";
    }
};

Q_DECLARE_METATYPE(QSharedPointer<SaveableData>);

#endif // SAVEABLEDATA_H
