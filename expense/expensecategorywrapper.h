#ifndef EXPENSECATEGORYWRAPPER_H
#define EXPENSECATEGORYWRAPPER_H

#include <QObject>

class ExpenseCategoryWrapper{
    Q_GADGET

public:
    enum ExpenseCategory{
        Travel,
        Food,
        Fun,
        Hygene,
        Utility,
        Homemaking,
        Taxes,
        Banking,
        Loss,
        Holiday
    };

    Q_ENUM(ExpenseCategory)

};

#endif // EXPENSECATEGORYWRAPPER_H
