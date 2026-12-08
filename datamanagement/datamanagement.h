#ifndef DATAMANAGEMENT_H
#define DATAMANAGEMENT_H

#include <QString>
#include <QList>
#include <QMap>
#include <QSharedPointer>
#include "../expense/expensecategory.h"
#include "../expense/recipt.h"
#include "../expense/budget.h"
#include "backupworker.h"



class DataManagement
{
public:
    static QString getBaseDir();
    static void setBaseDir(const QString& baseDir);
    static QString getBackupDir();
    static void setBackupDir(const QString& backupDir);
    static BackupWorker* getBackupWorker();
    static QList<int> getAvailableYears();
    static QList<QString> getAvailableMonthsInYear(const int year);
    static QString getDataFilePath(const int year, const QString& month, const QString& dataFileName);
    static QMap<ExpenseCategory, float> getExpenseData(const int year, const QString& month);
    static QList<QSharedPointer<Recipt>> getReceipts(const int year, const QString & month);
    static QSharedPointer<Budget> getBudget(const int year, const QString& month);
    static QList<QSharedPointer<AmortizedRecipt>> getActiveAmortizedRecipts();
    static void saveActiveAmortizedRecipt(QSharedPointer<AmortizedRecipt>& recipt);
    static void removeActiveAmortizedRecipt(QSharedPointer<AmortizedRecipt>& recipt);
    static QList<QSharedPointer<AmortizedRecipt>> getHistoricAmortizedRecipts();
    static void saveHistoricAmortizedRecipt(QSharedPointer<AmortizedRecipt>& recipt);
    static void saveRecurringRecipt(QSharedPointer<RecurringRecipt>& recipt);
    static QList<QSharedPointer<RecurringRecipt>> getRecurringRecipts();
    static void saveData(const QList<QSharedPointer<SaveableData>>& dataToSave, int year, int month, QString filename);

private:
    QString baseDir;
    QString backupDir;
    const QString seperator = "\\";

    DataManagement();
    DataManagement(const DataManagement&) = delete;
    DataManagement& operator=(const DataManagement&) = delete;
    static DataManagement& get();
    QString getBaseDirImpl() const;
    void setBaseDirImpl(const QString& baseDir);
    QString getBackupDirImpl() const;
    void setBackupDirImpl(const QString& backupDir);
    BackupWorker* getBackupWorkerImpl() const;
    QList<int> getAvailableYearsImpl() const;
    QList<QString> getAvailableMonthsInYearImpl(const int year) const;
    QString getDataFilePathImpl(const int year, const QString& month, const QString& dataFileName) const;
    QMap<ExpenseCategory, float> getExpenseDataImpl(const int year, const QString& month) const;
    QList<QSharedPointer<Recipt>> getReceiptsImpl(const int year, const QString & month);
    QSharedPointer<Budget> getBudgetImpl(const int year, const QString& month) const;
    QList<QSharedPointer<AmortizedRecipt>> getActiveAmortizedReciptsImpl() const;
    void saveActiveAmortizedReciptImpl(QSharedPointer<AmortizedRecipt>& recipt) const;
    void removeActiveAmortizedReciptImpl(QSharedPointer<AmortizedRecipt>& recipt) const;
    QList<QSharedPointer<AmortizedRecipt>> getHistoricAmortizedReciptsImpl() const;
    void saveHistoricAmortizedReciptImpl(QSharedPointer<AmortizedRecipt>& recipt) const;
    void saveRecurringReciptImpl(QSharedPointer<RecurringRecipt>& recipt) const;
    QList<QSharedPointer<RecurringRecipt>> getRecurringReciptsImpl() const;
    void saveDataImpl(const QList<QSharedPointer<SaveableData>>& dataToSave, int year, int month, QString filename) const;
};

#endif // DATAMANAGEMENT_H
