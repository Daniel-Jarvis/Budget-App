#ifndef EXPENSECATEGORY_H
#define EXPENSECATEGORY_H

#include <QString>
#include <QHash>

struct ExpenseCategory {
    QString name = "Invalid";
    bool inUse;
    bool operator==(const ExpenseCategory& other) const{
        bool equal = this->name == other.name;// QString::compare(name, other.name, Qt::CaseInsensitive);
        return equal;
    }
};

inline uint qHash(const ExpenseCategory& category){
    return qHash(category.name.toUpper());
}

inline bool operator<(const ExpenseCategory &a,
               const ExpenseCategory &b){
    return a.name < b.name;
}

#endif // EXPENSECATEGORY_H
