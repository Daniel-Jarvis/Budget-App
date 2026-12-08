#ifndef DATAHOLDER_H
#define DATAHOLDER_H

#include <QVariant>

class DataHolder{
public:
    virtual QVariant getData() const = 0;
    virtual bool hasAdditionalData() const{ return false; }
    virtual QList<QVariant> getAdditionalData() const {return QList<QVariant>{};};
};

#endif // DATAHOLDER_H
