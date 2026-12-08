#ifndef RECURRINGRECIPTMANAGER_H
#define RECURRINGRECIPTMANAGER_H

#include "../recipt.h"
#include <QList>
#include <QSharedPointer>

class RecurringReciptManager
{
public:
    static void save();
    static QList<QSharedPointer<RecurringRecipt>> getRecipts();
    static void addRecipt(const QSharedPointer<RecurringRecipt> recipt);
    static QDate addDate(const QSharedPointer<RecurringRecipt> recipt, const QDate& date, const int amount = 1);
    static QSharedPointer<Recipt> createNewRecipt(const QSharedPointer<RecurringRecipt> recurringRecipt, const QDate& date);
    static void updateRecipt(const QSharedPointer<RecurringRecipt> recurringRecipt);

private:
    QList<QSharedPointer<RecurringRecipt>> recipts;
    RecurringReciptManager();
    RecurringReciptManager(const RecurringReciptManager& other) = delete;
    RecurringReciptManager& operator=(const RecurringReciptManager&) = delete;
    static RecurringReciptManager& get();
    void saveImpl() const;
    QList<QSharedPointer<RecurringRecipt>> getReciptsImpl() const;
    void addReciptImpl(const QSharedPointer<RecurringRecipt> recipt);
    void updateReciptImpl(const QSharedPointer<RecurringRecipt> recurringRecipt) const;
};

#endif // RECURRINGRECIPTMANAGER_H
