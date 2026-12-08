#ifndef SQLDATAMANAGEMENT_H
#define SQLDATAMANAGEMENT_H
#include <QSqlDatabase>
#include <QString>
#include <QList>
#include <QMap>
#include <QSharedPointer>
#include "../expense/expensecategory.h"
#include "../expense/recipt.h"
#include "../expense/budget.h"
#include "../income/income.h"
#include "backupworker.h"

class SqlDataManagement
{
public:
    static bool initialized();
    static QString getBaseDir();
    static void setBaseDir(const QString& baseDir);
    ~SqlDataManagement();
    static QString getBackupDir();
    static void setBackupDir(const QString& backupDir);
    static BackupWorker* getBackupWorker();
    //saving
    static bool saveExpenseCategory(const ExpenseCategory& category);
    static bool saveExpenseCategories(const QSet<ExpenseCategory>& categories);
    static bool saveReceipt(const QSharedPointer<Recipt> receipt);
    static bool saveAmortizedRecipt(const QSharedPointer<AmortizedRecipt>& recipt);
    static bool saveRecurringRecipt(const QSharedPointer<RecurringRecipt>& recipt);
    static bool saveBudget(const QSharedPointer<Budget>& budget);
    static bool saveIncome(const QSharedPointer<Income>& income);
    //getting
    static QList<QString> getExpenseCategories();
    static QList<int> getAvailableYears();
    static QList<QString> getAvailableMonthsInYear(const int year);
    static QMap<ExpenseCategory, int> getExpenseData(const int year, const QString& month);
    static QList<QSharedPointer<Recipt>> getReceipts(const int year, const QString& month);
    static QList<QSharedPointer<RecurringRecipt>> getRecurringRecipts();
    static QList<QSharedPointer<AmortizedRecipt>> getAmortizedRecipts(bool active = true);
    static QSharedPointer<Budget> getBudget(const int year, const QString& month);
    static QList<QSharedPointer<Income>> getIncomes(const int year, const QString& month);
    //updating receipts
    static bool updateReceipt(const QSharedPointer<Recipt> receipt);
    static bool updateAmortizedReceipt(const QSharedPointer<AmortizedRecipt>& receipt);
    static bool updateRecurringReceipt(const QSharedPointer<RecurringRecipt>& receipt);
    static bool updateBudget(const QSharedPointer<Budget>& budget);
    static bool updateIncome(const QSharedPointer<Income>& income);
    //removal
    static bool removeReceipt(const int id);
    static bool removeRecurringReceipt(const int id);
    static bool removeAmortizedReceipt(const int id);
    static bool removeBudget(const int id);
    static bool clearExpenseCategories();
    static bool removeIncome(const int id);
    //data migration
    static void transferCategories();
    static void transferAmortizedReceipts();
    static void transferRecurringReceipts();
    static void transferRegularReceipts();
    static void transferBudgets();

private:
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    QString baseDir;
    QString backupDir;
    bool initSucceeded;
    SqlDataManagement();
    SqlDataManagement(const SqlDataManagement&) = delete;
    SqlDataManagement& operator=(const SqlDataManagement&) = delete;
    void initBaseDir();
    static SqlDataManagement& get();
    QString getBaseDirImpl() const;
    void setBaseDirImpl(const QString& baseDir);
    QString getBackupDirImpl() const;
    void setBackupDirImpl(const QString& backupDir);
    BackupWorker* getBackupWorkerImpl() const;
    //saving
    bool saveExpenseCategoryImpl(const ExpenseCategory& category);
    bool saveExpenseCategoriesImpl(const QSet<ExpenseCategory>& categories);
    bool saveReceiptImpl(const QSharedPointer<Recipt> receipt);
    bool saveAmortizedReciptImpl(const QSharedPointer<AmortizedRecipt>& recipt);
    bool saveRecurringReciptImpl(const QSharedPointer<RecurringRecipt>& recipt);
    bool saveBudgetImpl(const QSharedPointer<Budget>& budget);
    bool saveIncomeImpl(const QSharedPointer<Income>& income);
    //getting
    QList<QString> getExpenseCategoriesImpl();
    QList<int> getAvailableYearsImpl() const;
    QList<QString> getAvailableMonthsInYearImpl(const int year) const;
    QMap<ExpenseCategory, int> getExpenseDataImpl(const int year, const QString& month) const;
    QList<QSharedPointer<Recipt>> getReceiptsImpl(const int year, const QString& month);
    QList<QSharedPointer<AmortizedRecipt>> getAmortizedReciptsImpl(bool active = true) const;
    QList<QSharedPointer<RecurringRecipt>> getRecurringReciptsImpl();
    QSharedPointer<Budget> getBudgetImpl(const int year, const QString& month) const;
    QList<QSharedPointer<Income>> getIncomesImpl(const int year, const QString& month) const;
    //updating
    bool updateReceiptImpl(const QSharedPointer<Recipt> receipt);
    bool updateAmortizedReceiptImpl(const QSharedPointer<AmortizedRecipt>& receipt);
    bool updateRecurringReceiptImpl(const QSharedPointer<RecurringRecipt>& receipt);
    bool updateBudgetImpl(const QSharedPointer<Budget>& budget);
    bool updateIncomeImpl(const QSharedPointer<Income>& income);
    //removing
    bool removeReceiptImpl(const int id);
    bool removeRecurringReceiptImpl(const int id);
    bool removeAmortizedReceiptImpl(const int id);
    bool removeBudgetImpl(const int id);
    bool clearExpenseCategoriesImpl();
    bool removeIncomeImpl(const int id);
    //utility
    bool doSaveReceipt(const QSharedPointer<Recipt> receipt,  bool special, int* id = nullptr);
    bool doUpdateReceipt(const QSharedPointer<Recipt> receipt);
    bool doDeleteReceipt(const int id);

};

#endif // SQLDATAMANAGEMENT_H
