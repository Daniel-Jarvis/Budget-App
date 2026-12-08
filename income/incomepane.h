#ifndef INCOMEPANE_H
#define INCOMEPANE_H

#include "../categorypane.h"
#include "income.h"

class IncomePane : public CategoryPane
{
    Q_OBJECT

public:
    IncomePane(QWidget *parent = nullptr);
    void addIncome(QSharedPointer<Income>);

protected:
    void setupData() override;
    void setupBehaviour() override;
    QString dataFileName() override;
    QString monthDataFileName() override;
    QVariant loadMonthData(const int year, const int month) override;
    void loadData(const QDate date) override;

private slots:
    void createNewIncome();

private:
    bool validateIncome(const QSharedPointer<Income> income) const;
    // void loadData(QDate date);

};

#endif // INCOMEPANE_H
