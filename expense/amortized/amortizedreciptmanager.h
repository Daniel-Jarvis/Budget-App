#ifndef AMORTIZEDRECIPTMANAGER_H
#define AMORTIZEDRECIPTMANAGER_H

#include "../recipt.h"
#include <QList>
#include <QSharedPointer>

class AmortizedReciptManager
{
public:
    static void save();
    static QList<QSharedPointer<AmortizedRecipt>>& getRecipts();
    static QList<QSharedPointer<AmortizedRecipt>>& getHistoricRecipts();
    static void loadHistoricRecipts();
    static void addRecipt(const QSharedPointer<AmortizedRecipt>& recipt);
    static void makeHistoric(const QSharedPointer<AmortizedRecipt>& recipt);
    static QDate addDate(const QString& amortizationPeriod, const QDate& date, const int amount = 1);
    static QSharedPointer<Recipt> createNewRecipt(const QSharedPointer<AmortizedRecipt>& amortizedRecipt, const QDate& date);
    static void updateReceipt(const QSharedPointer<AmortizedRecipt>& amortizedRecipt);

private:
    QList<QSharedPointer<AmortizedRecipt>> recipts;
    QList<QSharedPointer<AmortizedRecipt>> justHistoricRecipts;
    QList<QSharedPointer<AmortizedRecipt>> historicRecipts;
    bool loadedHistoricRecipts;
    AmortizedReciptManager();
    AmortizedReciptManager(const AmortizedReciptManager& other) = delete;
    AmortizedReciptManager& operator=(const AmortizedReciptManager&) = delete;
    static AmortizedReciptManager& get();
    void saveImpl() const;
    QList<QSharedPointer<AmortizedRecipt>>& getReciptsImpl();
    QList<QSharedPointer<AmortizedRecipt>>& getHistoricReciptsImpl();
    void loadHistoricReciptsImpl();
    void addReciptImpl(const QSharedPointer<AmortizedRecipt>& recipt);
    void makeHistoricImpl(const QSharedPointer<AmortizedRecipt>& recipt);
    void updateReceiptImpl(const QSharedPointer<AmortizedRecipt>& amortizedRecipt) const;
};

#endif // AMORTIZEDRECIPTMANAGER_H
