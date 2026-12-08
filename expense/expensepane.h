#ifndef EXPENSEPANE_H
#define EXPENSEPANE_H

#include "../categorypane.h"
#include "recipt.h"
#include <QStandardItemModel>
#include <QStandardItem>
#include <QSharedPointer>

class ExpensePane : public CategoryPane
{
    Q_OBJECT
public:
    ExpensePane(QWidget *parent = nullptr);
    void addRecipt(const QSharedPointer<Recipt> reciptData);

protected:
    void setupData() override;
    void setupBehaviour() override;
    QString dataFileName() override;
    QString monthDataFileName() override;
    QVariant loadMonthData(const int year, const int month) override;

    void loadData(const QDate date) override;

protected slots:
    void deleteDay(DayWidget* dayWidget) override;

private:
    // void loadData(QDate date);
    ReciptItem loadLine(const QStringList& itemData);
    bool validateRecipt(const QSharedPointer<Recipt> recipt) const;

private slots:
    void createNewRecipt();
};

#endif // EXPENSEPANE_H
