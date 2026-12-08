#include "sqldatamanagement.h"
#include "../expense/expensecategorymanager.h"
#include "datamanagement.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QFile>
#include <QCoreApplication>

bool SqlDataManagement::initialized(){
    return get().initSucceeded;
}

QString SqlDataManagement::getBaseDir(){
    return get().getBaseDirImpl();
}

void SqlDataManagement::setBaseDir(const QString &baseDir){
    return get().setBaseDirImpl(baseDir);
}

SqlDataManagement::~SqlDataManagement(){
    db.close();
}

QString SqlDataManagement::getBackupDir(){
    return get().getBackupDirImpl();
}

void SqlDataManagement::setBackupDir(const QString &backupDir){
    get().setBackupDirImpl(backupDir);
}

BackupWorker *SqlDataManagement::getBackupWorker(){
    return get().getBackupWorkerImpl();
}

QList<int> SqlDataManagement::getAvailableYears(){
    return get().getAvailableYearsImpl();
}

QList<QString> SqlDataManagement::getAvailableMonthsInYear(const int year){
    return get().getAvailableMonthsInYearImpl(year);
}

QMap<ExpenseCategory, int> SqlDataManagement::getExpenseData(const int year, const QString &month){
    return get().getExpenseDataImpl(year, month);
}

QList<QSharedPointer<Recipt> > SqlDataManagement::getReceipts(const int year, const QString &month){
    return get().getReceiptsImpl(year, month);
}

bool SqlDataManagement::saveAmortizedRecipt(const QSharedPointer<AmortizedRecipt> &recipt){
    return get().saveAmortizedReciptImpl(recipt);
}

bool SqlDataManagement::saveRecurringRecipt(const QSharedPointer<RecurringRecipt> &recipt){
    return get().saveRecurringReciptImpl(recipt);
}

QList<QSharedPointer<RecurringRecipt> > SqlDataManagement::getRecurringRecipts(){
    return get().getRecurringReciptsImpl();
}

QList<QSharedPointer<AmortizedRecipt> > SqlDataManagement::getAmortizedRecipts(bool active){
    return get().getAmortizedReciptsImpl(active);
}

QSharedPointer<Budget> SqlDataManagement::getBudget(const int year, const QString &month){
    return get().getBudgetImpl(year, month);
}

QList<QSharedPointer<Income> > SqlDataManagement::getIncomes(const int year, const QString& month){
    return get().getIncomesImpl(year, month);
}

bool SqlDataManagement::removeRecurringReceipt(const int id){
    return get().removeRecurringReceiptImpl(id);
}

bool SqlDataManagement::removeAmortizedReceipt(const int id){
    return get().removeAmortizedReceiptImpl(id);
}

bool SqlDataManagement::removeBudget(const int id){
    return get().removeBudgetImpl(id);
}

bool SqlDataManagement::clearExpenseCategories(){
    return get().clearExpenseCategoriesImpl();
}

bool SqlDataManagement::removeIncome(const int id){
    return get().removeIncomeImpl(id);
}

bool SqlDataManagement::saveReceipt(const QSharedPointer<Recipt> receipt){
    return get().saveReceiptImpl(receipt);
}

bool SqlDataManagement::saveBudget(const QSharedPointer<Budget> &budget){
    return get().saveBudgetImpl(budget);
}

bool SqlDataManagement::saveIncome(const QSharedPointer<Income> &income){
    return get().saveIncomeImpl(income);
}

bool SqlDataManagement::updateReceipt(const QSharedPointer<Recipt> receipt){
    return get().updateReceiptImpl(receipt);
}

bool SqlDataManagement::updateAmortizedReceipt(const QSharedPointer<AmortizedRecipt> &recipt){
    return get().updateAmortizedReceiptImpl(recipt);
}

bool SqlDataManagement::updateRecurringReceipt(const QSharedPointer<RecurringRecipt> &receipt){
    return get().updateRecurringReceiptImpl(receipt);
}

bool SqlDataManagement::updateBudget(const QSharedPointer<Budget> &budget){
    return get().updateBudgetImpl(budget);
}

bool SqlDataManagement::updateIncome(const QSharedPointer<Income> &income){
    return get().updateIncomeImpl(income);
}

bool SqlDataManagement::removeReceipt(const int id){
    return get().removeReceiptImpl(id);
}

bool SqlDataManagement::saveExpenseCategory(const ExpenseCategory &category){
    return get().saveExpenseCategoryImpl(category);
}

bool SqlDataManagement::saveExpenseCategories(const QSet<ExpenseCategory> &categories){
    return get().saveExpenseCategoriesImpl(categories);
}

QList<QString> SqlDataManagement::getExpenseCategories(){
    return get().getExpenseCategoriesImpl();
}

void SqlDataManagement::transferCategories(){
    QFile file("D:\\budgeting\\data\\categories.txt");
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        qWarning() << "Failed to open expense category file.";
    }
    QTextStream in(&file);
    while(!in.atEnd()){
        QString line = in.readLine();
        auto parts = line.split(',');
        get().saveExpenseCategoryImpl({parts[0], true});
    }

    file.close();
    // auto categories = ExpenseCategoryManager::getCategories();
    // for(const ExpenseCategory& category : categories){
    //     get().saveExpenseCategoryImpl(category);
    // }
}

void SqlDataManagement::transferAmortizedReceipts(){
    QList<QSharedPointer<AmortizedRecipt>> activeReciepts = DataManagement::getActiveAmortizedRecipts();
    QList<QSharedPointer<AmortizedRecipt>> historicReciepts = DataManagement::getHistoricAmortizedRecipts();

    for(QSharedPointer<AmortizedRecipt> activeReciept : activeReciepts){
        get().saveAmortizedReciptImpl(activeReciept);
    }

    for(QSharedPointer<AmortizedRecipt> historicReciept : historicReciepts){
        get().saveAmortizedReciptImpl(historicReciept);
    }
}

void SqlDataManagement::transferRecurringReceipts(){
    auto receipts = DataManagement::getRecurringRecipts();
    for(QSharedPointer<RecurringRecipt> receipt : receipts){
        get().saveRecurringReciptImpl(receipt);
    }
}

void SqlDataManagement::transferRegularReceipts(){
    for(const int year : DataManagement::getAvailableYears()){
        for(const QString& month : DataManagement::getAvailableMonthsInYear(year)){
            for(auto receipt : DataManagement::getReceipts(year, month)){
                get().saveReceiptImpl(receipt);
            }
        }
    }
}

void SqlDataManagement::transferBudgets(){
    for(const int year : DataManagement::getAvailableYears()){
        for(const QString& month : DataManagement::getAvailableMonthsInYear(year)){
            QSharedPointer<Budget> budget = DataManagement::getBudget(year, month);
            if(budget)
                get().saveBudgetImpl(budget);
        }
    }
}


SqlDataManagement::SqlDataManagement() {
    initBaseDir();

    initSucceeded = false;
    db.setDatabaseName(baseDir + "/" + "data.db");//specify the database if not exists it's created
    if(!db.open()){
        qCritical() << "Failed to open database:" << db.lastError().text();
    }

    if(!db.transaction()){
        qCritical() << "Could not start transaction" << db.lastError().text();
        return;
    }


    QSqlQuery query(db);
    if(!query.exec("PRAGMA foreign_keys = ON")){
        qCritical() << "Failed to enable foreign keys on the database:" << query.lastError().text();
        return;
    }

    //Initialize all the tables

    //base recipts
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS RECEIPTS(
            ID INTEGER PRIMARY KEY AUTOINCREMENT,
            VENDOR TEXT NOT NULL,
            RECEIPT_DATE TEXT NOT NULL,
            TAX INTEGER NOT NULL,
            SPECIAL BOOLEAN NOT NULL
        )
    )")){
        qCritical() << "Failed to create the base recipt table:" << query.lastError().text();
        return;
    }

    if(!query.exec(R"(
        CREATE INDEX IF NOT EXISTS idx_receipts_date
        ON RECEIPTS(RECEIPT_DATE)
    )")){
        qCritical() << "Failed to create date index on the receipts table:" << query.lastError().text();
        return;
    }


    //recurring recipts
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS RECURRING(
            ID INTEGER PRIMARY KEY,
            RECEIPT_ID INTEGER NOT NULL UNIQUE,
            DELAY INTEGER NOT NULL,
            RECURRENCES INTEGER NOT NULL,
            TYPE TEXT NOT NULL,
            ACTIVE BOOLEAN NOT NULL,
            FOREIGN KEY (RECEIPT_ID)
                REFERENCES RECEIPTS(ID)
        )
    )")){
        qCritical() << "Failed to create recurring recipt table:" << query.lastError().text();
        return;
    }

    if(!query.exec(R"(
        CREATE INDEX IF NOT EXISTS idx_recurring_id ON RECURRING(RECEIPT_ID)
    )")){
        qCritical() << "Failed to create id index on the recurring recipts table:" << query.lastError().text();
        return;
    }

    //amortized recipts
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS AMORTIZED(
            ID INTEGER PRIMARY KEY,
            RECEIPT_ID INTEGER NOT NULL UNIQUE,
            LENGTH INTEGER NOT NULL,
            PASSED INTEGER NOT NULL,
            PERIOD TEXT NOT NULL,
            DONE BOOLEAN NOT NULL,
            FOREIGN KEY (RECEIPT_ID)
                REFERENCES RECEIPTS(ID)
        )
    )")){
        qCritical() << "Failed to create amortize recipts table:" << query.lastError().text();
        return;
    }

    if(!query.exec(R"(CREATE INDEX IF NOT EXISTS idx_amortized ON AMORTIZED(RECEIPT_ID, DONE))")){
        qCritical() << "Failed to create index on the amortized recipts table:" << query.lastError().text();
        return;
    }

    //receipt items
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS RECEIPT_ITEMS(
            ID INTEGER PRIMARY KEY,
            RECEIPT_ID INTEGER NOT NULL,
            BRAND TEXT NOT NULL,
            QUANTITY INTEGER NOT NULL,
            PRICE INTEGER NOT NULL,
            SIZE REAL NOT NULL,
            NAME TEXT NOT NULL,
            UNIT TEXT NOT NULL,
            CATEGORY TEXT NOT NULL,
            FOREIGN KEY (RECEIPT_ID) REFERENCES RECEIPTS(ID)
        )
    )")){
        qCritical() << "Failed to create table ITEMS:" << query.lastError().text();
        return;
    }

    if(!query.exec(R"(
        CREATE INDEX IF NOT EXISTS idx_receipt_items ON RECEIPT_ITEMS(RECEIPT_ID)
    )")){
        qCritical() << "Failed to create index on the items table:" << query.lastError().text();
        return;
    }

    //expense categories
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS EXPENSE_CATEGORIES(
            ID INTEGER PRIMARY KEY,
            NAME TEXT NOT NULL
        )
    )")){
        qCritical() << "Failed to create table EXPENSE_CATEGORIES:" << query.lastError().text();
        return;
    }

    //budget
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS BUDGET(
            ID INTEGER PRIMARY KEY,
            YEAR INTEGER NOT NULL,
            MONTH INTEGER NOT NULL
        )
    )")){
        qCritical() << "Failed to create table BUDGET:" << query.lastError().text();
        return;
    }


    if(!query.exec(R"(
        CREATE INDEX IF NOT EXISTS idx_budget ON BUDGET(YEAR, MONTH)
    )")){
        qCritical() << "Failed to create index on the budget:" << query.lastError().text();
        return;
    }

    //budget items
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS BUDGET_ITEMS(
            ID INTEGER PRIMARY KEY,
            BUDGET_ID INTEGER NOT NULL,
            CATEGORY TEXT NOT NULL,
            AMOUNT INTEGER NOT NULL,
            FOREIGN KEY (BUDGET_ID) REFERENCES BUDGET(ID)
        )
    )")){
        qCritical() << "failed to create table BUDGET_ITEMS:" << query.lastError().text();
        return;
    }

    if(!query.exec(R"(
        CREATE INDEX IF NOT EXISTS idx_budget_items ON BUDGET_ITEMS(BUDGET_ID)
    )")){
        qCritical() << "Failed to create index on the budget items:" << query.lastError().text();
        return;
    }

    //income
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS INCOME(
            ID INTEGER PRIMARY KEY,
            AMOUNT INTEGER NOT NULL,
            SOURCE TEXT NOT NULL,
            INCOME_DATE TEXT NOT NULL
        )
    )")){
        qCritical() << "Failed to create table INCOME:" << query.lastError().text();
        return;
    }

    if(!query.exec(R"(
        CREATE INDEX IF NOT EXISTS idx_income ON INCOME(INCOME_DATE)
    )")){
        qCritical() << "Failed to create index on the income:" << query.lastError().text();
        return;
    }

    if(!db.commit()){
        qCritical() << "Failed to commit changes:" << db.lastError().text();
        return;
    }

    initSucceeded = true;
}

void SqlDataManagement::initBaseDir(){
    QFile file(QCoreApplication::applicationDirPath() + "/launchproperties.txt");
    baseDir = "";
    backupDir = "";

    if(!file.exists())
        return;

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        qWarning() << "Failed to load startup properties";
        return;
    }
    QTextStream in(&file);

    baseDir = in.readLine();

    if(!in.atEnd())
        backupDir = in.readLine();

    file.close();
}

SqlDataManagement &SqlDataManagement::get(){
    static SqlDataManagement instance;
    return instance;
}

QString SqlDataManagement::getBaseDirImpl() const{
    return baseDir;
}

void SqlDataManagement::setBaseDirImpl(const QString &baseDir){
    this->baseDir = baseDir;

    QFile file(QCoreApplication::applicationDirPath() + "/launchproperties.txt");
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
        qWarning() << "Failed to write to the launch properties file.";
    }
    QTextStream out(&file);
    out << baseDir << "\n";
    out << backupDir;

    file.close();
}

QString SqlDataManagement::getBackupDirImpl() const{
    return backupDir;
}

void SqlDataManagement::setBackupDirImpl(const QString &backupDir){

    QFile file(QCoreApplication::applicationDirPath() + "/launchproperties.txt");
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
        qWarning() << "Failed to write to the launch properties file.";
        return;
    }
    QTextStream out(&file);
    out << baseDir << "\n";
    out << backupDir;

    this->backupDir = backupDir;

    file.close();
}

BackupWorker *SqlDataManagement::getBackupWorkerImpl() const{
    return new BackupWorker(baseDir, backupDir);
}

QList<int> SqlDataManagement::getAvailableYearsImpl() const{
    QList<int> years;
    QSqlQuery query;
    if(!query.exec(R"(
        SELECT DISTINCT strftime('%Y', RECEIPT_DATE) AS YEAR
        FROM RECEIPTS
    )")){
        qWarning() << "Failed to get recipt years.";
        return years;
    }

    while(query.next()){
        years.append(query.value("YEAR").toString().toInt());
    }
    return years;
}

QList<QString> SqlDataManagement::getAvailableMonthsInYearImpl(const int year) const{
    QList<QString> months;
    QString yearStr = QString::number(year);

    QSqlQuery query;
    if(!query.prepare(R"(
        SELECT DISTINCT strftime('%m', RECEIPT_DATE) AS MONTH
        FROM RECEIPTS
        WHERE strftime('%Y', RECEIPT_DATE) = :YEAR
    )")){
        qWarning() << "Failed to prepare statement for getting receipt months.";
        return months;
    }

    query.bindValue(":YEAR", yearStr);

    if(!query.exec()){
        qWarning() << "Failed to execute statement for querying for receipt months.";
        return months;
    }

    while(query.next()){
        int monthNo = query.value("MONTH").toInt();
        QLocale locale;
        months.append(locale.monthName(monthNo));
    }

    return months;
}

QMap<ExpenseCategory, int> SqlDataManagement::getExpenseDataImpl(const int year, const QString &month) const{
    QMap<ExpenseCategory, int> map;

    QSqlQuery query;
    if(!query.prepare(R"(
        SELECT RECEIPT_ITEMS.CATEGORY, SUM(RECEIPT_ITEMS.PRICE) AS TOTAL
        FROM RECEIPTS
        JOIN RECEIPT_ITEMS ON RECEIPTS.ID = RECEIPT_ITEMS.RECEIPT_ID
        WHERE RECEIPTS.RECEIPT_DATE >= :START
            AND RECEIPTS.RECEIPT_DATE < :END
            AND RECEIPTS.SPECIAL = FALSE
        GROUP BY RECEIPT_ITEMS.CATEGORY
    )")){
        qCritical() << "Failed to prepare statement for getting category totals:" << query.lastError().text();
        return map;
    }

    QDate date = QDate::fromString(
        QString("%1 %2").arg(month).arg(year),
        "MMMM yyyy"
        );

    QString start = date.toString("yyyy-MM-dd");
    QString end = date.addMonths(1).toString("yyyy-MM-dd");

    query.bindValue(":START", start);
    query.bindValue(":END", end);

    if(!query.exec()){
        qCritical() << "Failed to execute statement for getting category totals:" << query.lastError().text();
        return map;
    }

    while(query.next()){
        QString category = query.value("CATEGORY").toString();
        map[ExpenseCategoryManager::getCategory(category)] = query.value("TOTAL").toInt();
    }
    return map;
}

QList<QSharedPointer<Recipt> > SqlDataManagement::getReceiptsImpl(const int year, const QString &month){
    QList<QSharedPointer<Recipt>> receipts;

    QSqlQuery query;
    if(!query.prepare(R"(
        SELECT
            RECEIPTS.ID,
            RECEIPTS.VENDOR,
            RECEIPTS.RECEIPT_DATE,
            RECEIPTS.TAX,

            RECEIPT_ITEMS.ID,
            RECEIPT_ITEMS.UNIT,
            RECEIPT_ITEMS.NAME,
            RECEIPT_ITEMS.PRICE,
            RECEIPT_ITEMS.QUANTITY,
            RECEIPT_ITEMS.CATEGORY,
            RECEIPT_ITEMS.SIZE,
            RECEIPT_ITEMS.BRAND

        FROM RECEIPTS
        JOIN RECEIPT_ITEMS ON RECEIPTS.ID = RECEIPT_ITEMS.RECEIPT_ID
        WHERE RECEIPTS.RECEIPT_DATE >= :START
            AND RECEIPTS.RECEIPT_DATE < :END
            AND RECEIPTS.SPECIAL = FALSE
    )")){
        qCritical() << "Failed to prepare statement for getting category totals:" << query.lastError().text();
        return receipts;
    }

    QDate date = QDate::fromString(
        QString("%1 %2").arg(month).arg(year),
        "MMMM yyyy"
        );

    QString start = date.toString("yyyy-MM-dd");
    QString end = date.addMonths(1).toString("yyyy-MM-dd");

    query.bindValue(":START", start);
    query.bindValue(":END", end);

    if(!query.exec()){
        qCritical() << "Failed to execute statement for getting category totals:" << query.lastError().text();
        return receipts;
    }

    QSharedPointer<Recipt> receipt;
    int id = -1;
    while(query.next()){
        int newId = query.value("RECEIPTS.ID").toInt();
        if(id != newId){
            id = newId;
            if(receipt)
                receipts.append(receipt);

            receipt = QSharedPointer<Recipt>::create();
            receipt->id = id;
            receipt->date = QDate::fromString(query.value("RECEIPT_DATE").toString(), "yyyy-MM-dd");
            receipt->vendor = query.value("VENDOR").toString();
            ReciptItem tax;
            tax.name = "Tax";
            tax.price = query.value("TAX").toInt() / 100.0;
        }

        ReciptItem item;
        item.id = query.value("RECEIPT_ITEMS.ID").toInt();
        item.unit = query.value("UNIT").toString();
        item.name = query.value("NAME").toString();
        item.price = query.value("PRICE").toInt() / 100.0;
        item.quantity = query.value("QUANTITY").toInt();
        item.type = ExpenseCategoryManager::getCategory(query.value("CATEGORY").toString());
        item.size = query.value("SIZE").toDouble();
        item.brand = query.value("BRAND").toString();

        receipt->items.append(item);
    }
    if(receipt)
        receipts.append(receipt);
    return receipts;

}

QList<QSharedPointer<AmortizedRecipt> > SqlDataManagement::getAmortizedReciptsImpl(bool active) const{
    QList<QSharedPointer<AmortizedRecipt>> receipts;

    QSqlQuery query;
    if(!query.prepare(R"(
        SELECT
            RECEIPTS.ID,
            RECEIPTS.VENDOR,
            RECEIPTS.RECEIPT_DATE,
            RECEIPTS.TAX,

            AMORTIZED.LENGTH,
            AMORTIZED.PASSED,
            AMORTIZED.PERIOD,

            RECEIPT_ITEMS.ID,
            RECEIPT_ITEMS.UNIT,
            RECEIPT_ITEMS.NAME,
            RECEIPT_ITEMS.PRICE,
            RECEIPT_ITEMS.QUANTITY,
            RECEIPT_ITEMS.CATEGORY,
            RECEIPT_ITEMS.SIZE,
            RECEIPT_ITEMS.BRAND

        FROM RECEIPTS
        JOIN AMORTIZED ON AMORTIZED.RECEIPT_ID = RECEIPTS.ID
        JOIN RECEIPT_ITEMS ON RECEIPTS.ID = RECEIPT_ITEMS.RECEIPT_ID
        WHERE AMORTIZED.DONE = :DONE
        ORDER BY RECEIPTS.ID
    )")){
        qCritical() << "Failed to prepare query for getting amortized recipts:" << query.lastError().text();
        return receipts;
    }

    query.bindValue(":DONE", !active);
    if(!query.exec()){
        qWarning() << "Failed to execute query for getting amortized receipts:" << query.lastError().text();
        return receipts;
    }

    QSharedPointer<AmortizedRecipt> receipt;
    int id = -1;
    while(query.next()){
        int newId = query.value("RECEIPTS.ID").toInt();
        if(id != newId){
            id = newId;
            if(receipt)
                receipts.append(receipt);

            receipt = QSharedPointer<AmortizedRecipt>::create();
            receipt->id = id;
            receipt->amortizationPeriod = query.value("PERIOD").toString();
            receipt->amortizationsPassed = query.value("PASSED").toInt();
            receipt->length = query.value("LENGTH").toInt();
            receipt->date = QDate::fromString(query.value("RECEIPT_DATE").toString(), "yyyy-MM-dd");
            receipt->vendor = query.value("VENDOR").toString();
            ReciptItem tax;
            tax.name = "Tax";
            tax.price = query.value("TAX").toInt() / 100.0;
        }

        ReciptItem item;
        item.id = query.value("RECEIPT_ITEMS.ID").toInt();
        item.unit = query.value("UNIT").toString();
        item.name = query.value("NAME").toString();
        item.price = query.value("PRICE").toInt() / 100.0;
        item.quantity = query.value("QUANTITY").toInt();
        item.type = ExpenseCategoryManager::getCategory(query.value("CATEGORY").toString());
        item.size = query.value("SIZE").toDouble();
        item.brand = query.value("BRAND").toString();

        receipt->items.append(item);
    }
    if(receipt)
        receipts.append(receipt);

    return receipts;

}

bool SqlDataManagement::saveAmortizedReciptImpl(const QSharedPointer<AmortizedRecipt> &recipt){
    if(!db.transaction()){
        qWarning() << "Falied to begin transaction for saving amortized receipt:" << db.lastError().text();
        return false;
    }

    QSqlQuery query(db);
    int id;
    if(!doSaveReceipt(recipt, true, &id)){
        db.rollback();
        return false;
    }

    if(!query.prepare(R"(
        INSERT INTO AMORTIZED (RECEIPT_ID, LENGTH, PASSED, PERIOD, DONE)
        VALUES (:RECEIPT_ID, :LENGTH, :PASSED, :PERIOD, :DONE)
    )")){
        qWarning() << "Failed to prepare statement for saving amortized receipts to amortized table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":RECEIPT_ID", id);
    query.bindValue(":LENGTH", recipt->length);
    query.bindValue(":PASSED", recipt->amortizationsPassed);
    query.bindValue(":PERIOD", recipt->amortizationPeriod);
    query.bindValue(":DONE", recipt->isDone);
    if(!query.exec()){
        qWarning() << "Failed to execute query for saving amortized recipt into amortized table:" << query.lastError().text();
        db.rollback();
        return false;
    }

    if(!db.commit()){
        qWarning() << "Failed to commit changes for saving amortized receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::saveRecurringReciptImpl(const QSharedPointer<RecurringRecipt> &recipt){
    if(!db.transaction()){
        qWarning() << "Falied to begin transaction for saving recurring receipt:" << db.lastError().text();
        return false;
    }

    QSqlQuery query(db);
    int id;
    if(!doSaveReceipt(recipt, true, &id)){
        db.rollback();
        return false;
    }

    if(!query.prepare(R"(
        INSERT INTO RECURRING (RECEIPT_ID, DELAY, RECURRENCES, TYPE, ACTIVE)
        VALUES (:RECEIPT_ID, :DELAY, :RECURRENCES, :TYPE, :ACTIVE)
    )")){
        qWarning() << "Failed to prepare statement for saving recurring receipts to amortized table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":RECEIPT_ID", id);
    query.bindValue(":DELAY", recipt->recurrenceDelay);
    query.bindValue(":RECURRENCES", recipt->recurrences);
    query.bindValue(":TYPE", recipt->periodType);
    query.bindValue(":ACTIVE", true);
    if(!query.exec()){
        qWarning() << "Failed to execute query for saving recurring recipt into amortized table:" << query.lastError().text();
        db.rollback();
        return false;
    }

    if(!db.commit()){
        qWarning() << "Failed to commit changes for saving recurring receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::saveBudgetImpl(const QSharedPointer<Budget> &budget){
    if(!db.transaction()){
        qWarning() << "Failed to start a transaction for saving budget:" << db.lastError().text();
        return false;
    }

    QSqlQuery query;
    if(!query.prepare(R"(
        INSERT INTO BUDGET (YEAR, MONTH)
        VALUES (:YEAR, :MONTH)
    )")){
        qWarning() << "Failed to prepare statement for saving budget to BUDGET table:" << query.lastError().text();
        db.rollback();
        return false;
    }

    query.bindValue(":YEAR", budget->year);
    query.bindValue(":MONTH", budget->month);

    if(!query.exec()){
        qWarning() << "Failed to execute statement for saving budget to BUDGET table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    int id = query.lastInsertId().toInt();
    budget->id = id;

    if(!query.prepare(R"(
        INSERT INTO BUDGET_ITEMS (BUDGET_ID, CATEGORY, AMOUNT)
        VALUES (:BUDGET_ID, :CATEGORY, :AMOUNT)
    )")){
        db.rollback();
        qWarning() << "Failed to prepare statement for adding budget item:" << query.lastError().text();
        return false;
    }

    for(auto it = budget->budgetMap.cbegin(); it != budget->budgetMap.cend(); it++){
        ExpenseCategory category = it.key();
        float value = it.value();
        query.bindValue(":BUDGET_ID", id);
        query.bindValue(":CATEGORY", category.name);
        query.bindValue(":AMOUNT", value*100);
        if(!query.exec()){
            db.rollback();
            qWarning() << "Failed to execute query adding budget item to database:" << query.lastError().text();
            return false;
        }
    }

    if(!db.commit()){
        db.rollback();
        qWarning() << "Failed to commit transaction for saving budget:" << db.lastError().text();
        return false;
    }
    return true;
}

bool SqlDataManagement::saveIncomeImpl(const QSharedPointer<Income> &income){

    // CREATE TABLE IF NOT EXISTS INCOME(
    //     ID INTEGER PRIMARY KEY,
    //     AMOUNT INTEGER NOT NULL,
    //     SOURCE TEXT NOT NULL,
    //     INCOME_DATE TEXT NOT NULL
    //     )

    QSqlQuery query;
    if(!query.prepare(R"(
        INSERT INTO INCOME (AMOUNT, SOURCE, INCOME_DATE)
        VALUES (:AMOUNT, :SOURCE, :INCOME_DATE)
    )")){
        qWarning() << "Failed to prepare statement for saving income to INCOME table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":AMOUNT", income->amount*100);
    query.bindValue(":INCOME_DATE", income->date.toString("yyyy-MM-dd"));
    query.bindValue(":SOURCE", income->source);


    if(!query.exec()){
        qWarning() << "Failed to execute query for saving income into INCOME table:" << query.lastError().text();
        return false;
    }

    income->id = query.lastInsertId().toInt();

    return true;
}

QList<QSharedPointer<RecurringRecipt> > SqlDataManagement::getRecurringReciptsImpl(){
    QList<QSharedPointer<RecurringRecipt>> receipts;

    QSqlQuery query;
    if(!query.exec(R"(
        SELECT
            RECEIPTS.ID,
            RECEIPTS.VENDOR,
            RECEIPTS.RECEIPT_DATE,
            RECEIPTS.TAX,

            RECURRING.DELAY,
            RECURRING.RECURRENCES,
            RECURRING.TYPE,

            RECEIPT_ITEMS.ID,
            RECEIPT_ITEMS.UNIT,
            RECEIPT_ITEMS.NAME,
            RECEIPT_ITEMS.PRICE,
            RECEIPT_ITEMS.QUANTITY,
            RECEIPT_ITEMS.CATEGORY,
            RECEIPT_ITEMS.SIZE,
            RECEIPT_ITEMS.BRAND

        FROM RECURRING
        JOIN RECEIPTS ON RECURRING.RECEIPT_ID = RECEIPTS.ID
        JOIN RECEIPT_ITEMS ON RECEIPTS.ID = RECEIPT_ITEMS.RECEIPT_ID
        WHERE RECURRING.ACTIVE = TRUE
        ORDER BY RECEIPTS.ID
    )")){
        qCritical() << "Failed to execute query for getting recurring recipts:" << query.lastError().text();
        return receipts;
    }

    QSharedPointer<RecurringRecipt> receipt;
    int id = -1;
    while(query.next()){
        int newId = query.value("RECEIPTS.ID").toInt();
        if(id != newId){
            id = newId;
            if(receipt)
                receipts.append(receipt);

            receipt = QSharedPointer<RecurringRecipt>::create();
            receipt->id = id;
            receipt->recurrences = query.value("RECURRENCES").toInt();
            receipt->recurrenceDelay = query.value("DELAY").toInt();
            receipt->periodType = query.value("TYPE").toString();
            receipt->date = QDate::fromString(query.value("RECEIPT_DATE").toString(), "yyyy-MM-dd");
            receipt->vendor = query.value("VENDOR").toString();
            ReciptItem tax;
            tax.name = "Tax";
            tax.price = query.value("TAX").toInt() / 100.0;
        }

        ReciptItem item;
        item.id = query.value("RECEIPT_ITEMS.ID").toInt();
        item.unit = query.value("UNIT").toString();
        item.name = query.value("NAME").toString();
        item.price = query.value("PRICE").toInt() / 100.0;
        item.quantity = query.value("QUANTITY").toInt();
        item.type = ExpenseCategoryManager::getCategory(query.value("CATEGORY").toString());
        item.size = query.value("SIZE").toDouble();
        item.brand = query.value("BRAND").toString();

        receipt->items.append(item);
    }
    if(receipt)
        receipts.append(receipt);

    return receipts;
}

QSharedPointer<Budget> SqlDataManagement::getBudgetImpl(const int year, const QString &month) const{
    QSharedPointer<Budget> budget = nullptr;
    QSqlQuery query;
    //TODO: honestly, month and year should be stored as text with an index on it, but with how
    //          little data this table will see this schema is fine despite its unoptimality
    if(!query.prepare(R"(
        SELECT
            BUDGET.ID,
            BUDGET.YEAR,
            BUDGET.MONTH,
            BUDGET_ITEMS.CATEGORY,
            BUDGET_ITEMS.AMOUNT

        FROM BUDGET
        JOIN BUDGET_ITEMS ON BUDGET_ITEMS.BUDGET_ID = BUDGET.ID
        WHERE BUDGET.YEAR = :YEAR
            AND BUDGET.MONTH = :MONTH
    )")){
        qWarning() << "Failed to prepare statement for getting budget:" << query.lastError().text();
        return budget;
    }

    QLocale locale;
    QDate date = locale.toDate(month + " 2026", "MMMM yyyy");
    query.bindValue(":YEAR", year);
    query.bindValue(":MONTH", date.month());

    if(!query.exec()){
        qWarning() << "Failed to execute statement for getting the budget:" << query.lastError().text();
        return budget;
    }

    budget = QSharedPointer<Budget>::create();
    budget->year = year;
    budget->month = date.month();
    while(query.next()){
        budget->id = query.value("ID").toInt();
        ExpenseCategory category = ExpenseCategoryManager::getCategory(query.value("CATEGORY").toString());
        budget->budgetMap[category] = query.value("AMOUNT").toInt()/100.0;
    }


    return budget;
}

QList<QSharedPointer<Income> > SqlDataManagement::getIncomesImpl(const int year, const QString& month) const{
    QList<QSharedPointer<Income>> incomes;
    QSqlQuery query;

    if(!query.prepare(R"(
        SELECT
            ID,
            AMOUNT,
            SOURCE,
            INCOME_DATE
        FROM INCOME
        WHERE INCOME_DATE >= :START
            AND INCOME_DATE < :END
    )")){
        qWarning() << "Failed to prepare query for getting incomes:" << query.lastError();
        return incomes;
    }

    QDate date = QDate::fromString(
        QString("%1 %2").arg(month).arg(year),
        "MMMM yyyy"
        );

    QString start = date.toString("yyyy-MM-dd");
    QString end = date.addMonths(1).toString("yyyy-MM-dd");

    query.bindValue(":START", start);
    query.bindValue(":END", end);

    if(!query.exec()){
        qWarning() << "Failed to execute query for getting incomes:" << query.lastError();
        return incomes;
    }

    QSharedPointer<Income> income;
    while(query.next()){
        income = QSharedPointer<Income>::create();

        income->id = query.value("ID").toInt();
        income->amount = query.value("AMOUNT").toInt() / 100.0;
        income->source = query.value("SOURCE").toString();
        income->date = QDate::fromString(query.value("INCOME_DATE").toString(), "yyyy-MM-dd");

        incomes.append(income);
    }

    return incomes;
}

bool SqlDataManagement::saveReceiptImpl(const QSharedPointer<Recipt> receipt){
    if(!db.transaction()){
        qWarning() << "Failed to start a new transaction for saving a receipt:" << db.lastError().text();
        return false;
    }

    if(!doSaveReceipt(receipt, false)){
        db.rollback();
        return false;
    }

    if(!db.commit()){
        qWarning() << "Failed to commit transaction for saving a receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::updateReceiptImpl(const QSharedPointer<Recipt> receipt){
    if(!db.transaction()){
        qWarning() << "Failed to start a new transaction for updating a receipt:" << db.lastError().text();
        return false;
    }

    if(!doUpdateReceipt(receipt)){
        db.rollback();
        return false;
    }


    if(!db.commit()){
        qWarning() << "Failed to commit transaction for updating a receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::updateAmortizedReceiptImpl(const QSharedPointer<AmortizedRecipt> &receipt){
    if(!db.transaction()){
        qWarning() << "Failed to start a new transaction for updating amortized receipt:" << db.lastError().text();
        return false;
    }

    if(!doUpdateReceipt(receipt)){
        db.rollback();
        return false;
    }

    QSqlQuery query(db);
    if(!query.prepare(R"(
        UPDATE AMORTIZED
        SET LENGTH = :LENGTH,
            PASSED = :PASSED,
            PERIOD = :PERIOD,
            DONE = :DONE
        WHERE RECEIPT_ID = :ID
    )")){
        qWarning() << "Failed to prepare statement for updating amortized receipt in amortized table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":ID", receipt->id);
    query.bindValue(":LENGTH", receipt->length);
    query.bindValue(":PASSED", receipt->amortizationsPassed);
    query.bindValue(":PERIOD", receipt->amortizationPeriod);
    query.bindValue(":DONE", receipt->isDone);
    if(!query.exec()){
        qWarning() << "Failed to execute query for saving amortized recipt into amortized table:" << query.lastError().text();
        db.rollback();
        return false;
    }


    if(!db.commit()){
        qWarning() << "Failed to commit transaction for updating amortized receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::updateRecurringReceiptImpl(const QSharedPointer<RecurringRecipt> &receipt){
    if(!db.transaction()){
        qWarning() << "Failed to start a new transaction for updating recurring receipt:" << db.lastError().text();
        return false;
    }

    if(!doUpdateReceipt(receipt)){
        db.rollback();
        return false;
    }

    QSqlQuery query(db);
    if(!query.prepare(R"(
        UPDATE RECURRING
        SET DELAY = :DELAY,
            RECURRENCES = :RECURRENCES,
            TYPE = :TYPE,
            ACTIVE = :ACTIVE
        WHERE RECEIPT_ID = :ID
    )")){
        qWarning() << "Failed to prepare statement for updating amortized receipt in recurring table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":ID", receipt->id);
    query.bindValue(":DELAY", receipt->recurrenceDelay);
    query.bindValue(":RECURRENCES", receipt->recurrences);
    query.bindValue(":TYPE", receipt->periodType);
    query.bindValue(":ACTIVE", receipt->active);
    if(!query.exec()){
        qWarning() << "Failed to execute query for saving amortized recipt into recurring table:" << query.lastError().text();
        db.rollback();
        return false;
    }

    if(!db.commit()){
        qWarning() << "Failed to commit transaction for updating recurring receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::updateBudgetImpl(const QSharedPointer<Budget> &budget){
    //if no rows affected when updating the budget items then know we have to add it
    if(!db.transaction()){
        qWarning() << "Failed to start transaction for updating budget:" << db.lastError().text();
        return false;
    }

    QSqlQuery updateQuery(db);
    if(!updateQuery.prepare(R"(
        UPDATE BUDGET_ITEMS
        SET AMOUNT = :AMOUNT
        WHERE BUDGET_ID = :ID
            AND CATEGORY = :CATEGORY
    )")){
        db.rollback();
        qWarning() << "Failed to prepare statement for updating budget item:" << updateQuery.lastError().text();
        return false;
    }

    QSqlQuery saveQuery(db);
    if(!saveQuery.prepare(R"(
        INSERT INTO BUDGET_ITEMS (BUDGET_ID, CATEGORY, AMOUNT)
        VALUES (:ID, :CATEGORY, :AMOUNT)
    )")){
        db.rollback();
        qWarning() << "Failed to prepare statement for adding budget item:" << saveQuery.lastError().text();
        return false;
    }


    for(auto it = budget->budgetMap.cbegin(); it != budget->budgetMap.cend(); it++){
        ExpenseCategory category = it.key();
        float value = it.value();
        updateQuery.bindValue(":ID", budget->id);
        updateQuery.bindValue(":CATEGORY", category.name);
        updateQuery.bindValue(":AMOUNT", value*100);
        if(!updateQuery.exec()){
            db.rollback();
            qWarning() << "Failed to execute query adding budget item to database:" << updateQuery.lastError().text();
            return false;
        }

        if(updateQuery.numRowsAffected() != 0)
            continue;

        saveQuery.bindValue(":ID", budget->id);
        saveQuery.bindValue(":CATEGORY", category.name);
        saveQuery.bindValue(":AMOUNT", value*100);
        if(!saveQuery.exec()){
            db.rollback();
            qWarning() << "Failed to execute query adding budget item to database:" << saveQuery.lastError().text();
            return false;
        }
    }

    if(!db.commit()){
        qWarning() << "Failed to commit transaction for updating budget:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;

}

bool SqlDataManagement::updateIncomeImpl(const QSharedPointer<Income> &income){

    QSqlQuery query;
    if(!query.prepare(R"(
        UPDATE INCOME
        SET AMOUNT = :AMOUNT,
            SOURCE = :SOURCE,
            INCOME_DATE = :INCOME_DATE
        WHERE ID = :ID
    )")){
        qWarning() << "Failed to prepare statement for updating income:" << query.lastError();
        return false;
    }

    query.bindValue("ID", income->id);
    query.bindValue(":AMOUNT", income->amount);
    query.bindValue(":SOURCE", income->source);
    query.bindValue(":INCOME_DATE", income->date.toString("yyyy-MM-dd"));

    if(!query.exec()){
        qWarning() << "Failed to execute statement for updating income:" << query.lastError();
        return false;
    }

    return true;
}

bool SqlDataManagement::removeReceiptImpl(const int id){
    if(!db.transaction()){
        qWarning() << "Failed to begin transaction for removing receipt:" << db.lastError().text();
        return false;
    }

    if(!doDeleteReceipt(id)){
        db.rollback();
        return false;
    }

    if(!db.commit()){
        qWarning() << "Failed to commit transaction for removing receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::removeRecurringReceiptImpl(const int id){

    if(!db.transaction()){
        qWarning() << "Couldn't start a new transaction for removing a recurring receipt:" << db.lastError().text();
        return false;
    }

    if(!doDeleteReceipt(id)){
        db.rollback();
        return false;
    }

    //recurring table
    QSqlQuery query(db);
    if(!query.prepare("DELETE FROM RECURRING WHERE RECEIPT_ID = :ID")){
        qWarning() << "Failed to prapare statement for deleting data from RECURRING table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":ID", id);
    if(!query.exec()){
        qWarning() << "Failed to execute statement for deleting data from RECURRING table:" << query.lastError().text();
        db.rollback();
        return false;
    }

    if(!db.commit()){
        qWarning() << "Failed to commit transaction for removing a recurring receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}

bool SqlDataManagement::removeAmortizedReceiptImpl(const int id){

    if(!db.transaction()){
        qWarning() << "Couldn't start a new transaction for removing an amortized receipt:" << db.lastError().text();
        return false;
    }

    if(!doDeleteReceipt(id)){
        db.rollback();
        return false;
    }

    //recurring table
    QSqlQuery query(db);
    if(!query.prepare("DELETE FROM AMORTIZED WHERE RECEIPT_ID = :ID")){
        qWarning() << "Failed to prapare statement for deleting data from amortized table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":ID", id);
    if(!query.exec()){
        qWarning() << "Failed to execute statement for deleting data from amortized table:" << query.lastError().text();
        db.rollback();
        return false;
    }

    if(!db.commit()){
        qWarning() << "Failed to commit transaction for removing an amortized receipt:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::removeBudgetImpl(const int id){

    if(!db.transaction()){
        qWarning() << "Failed to begin a transaction for deleting a budget:" << db.lastError().text();
        return false;
    }

    QSqlQuery query(db);
    if(!query.prepare("DELETE FROM BUDGET WHERE ID = :ID")){
        qWarning() << "Failed to prepare statement for deleting budget from BUDGET table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":ID", id);
    if(!query.exec()){
        qWarning() << "Failed to execute statement for deleting budget from BUDGET table:" << query.lastError().text();
        db.rollback();
        return false;
    }

    if(!query.prepare("DELETE FROM BUDGET_ITEMS WHERE BUDGET_ID = :ID")){
        qWarning() << "Failed to prepare statement for deleting budget from BUDGE_ITEMS table:" << query.lastError().text();
        db.rollback();
        return false;
    }
    query.bindValue(":ID", id);
    if(!query.exec()){
        qWarning() << "Failed to execute statement for deleting budget from BUDGET_ITEMS table:" << query.lastError().text();
        db.rollback();
        return false;
    }

    if(!db.commit()){
        qWarning() << "Failed to commit a transaction for deleting a budget:" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

bool SqlDataManagement::clearExpenseCategoriesImpl(){
    QSqlQuery query;
    if(!query.exec("DELETE FROM EXPENSE_CATEGORIES")){
        qWarning() << "Failed to execute statement for clearing expense categories.";
        return false;
    }
    return true;
}

bool SqlDataManagement::removeIncomeImpl(const int id){
    QSqlQuery query;

    if(!query.prepare("DELETE FROM INCOME WHERE ID = :ID")){
        qWarning() << "Failed to prepare statement for deleting income:" << query.lastError();
        return false;
    }

    query.bindValue(":ID", id);

    if(!query.exec()){
        qWarning() << "Failed to execute statement for deleting income:" << query.lastError();
        return false;
    }

    return true;
}

bool SqlDataManagement::saveExpenseCategoryImpl(const ExpenseCategory &category){
    QSqlQuery query;
    if(!query.prepare(R"(
        INSERT INTO EXPENSE_CATEGORIES (NAME)
        VALUES (:NAME)
    )")){
        qWarning() << "failed to prepare statement for saving expanse category:" << query.lastError().text();
        return false;
    }

    query.bindValue(":NAME", category.name);

    if(!query.exec()){
        qWarning() << "Failed to execute prepared statement for saving expense category:" << query.lastError().text();
        return false;
    }
    return true;
}

bool SqlDataManagement::saveExpenseCategoriesImpl(const QSet<ExpenseCategory> &categories){
    if(!db.transaction()){
        qWarning() << "Failed to start transaction for saving expense catagories" << db.lastError().text();
        return false;
    }

    QSqlQuery query;
    if(!query.prepare(R"(
        INSERT INTO EXPENSE_CATEGORIES (NAME)
        VALUES (:NAME)
    )")){
        qWarning() << "Failed to prepare statement for saving expense catagories:" << query.lastError().text();
        db.rollback();
        return false;
    }

    for(auto it  = categories.cbegin(); it != categories.cend(); it++){
        query.bindValue(":NAME", (*it).name);
        if(!query.exec()){
            qWarning() << "Failed to execute statement for saving expense categories" << query.lastError().text();
            db.rollback();
            return false;
        }
    }

    if(!db.commit()){
        qWarning() << "Failed to start transaction for saving expense catagories" << db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

QList<QString> SqlDataManagement::getExpenseCategoriesImpl(){
    QSqlQuery query;
    QList<QString> categories;

    if(!query.exec(R"(
        SELECT NAME
        FROM EXPENSE_CATEGORIES
    )")){
        qWarning() << "Failed to get expense categories:" << query.lastError().text();
        return categories;
    }

    while(query.next()){
        categories.append(query.value("NAME").toString());
    }
    return categories;
}


bool SqlDataManagement::doSaveReceipt(const QSharedPointer<Recipt> receipt,  bool special, int* id){

    QSqlQuery query(db);

    if(!query.prepare(R"(
        INSERT INTO RECEIPTS (VENDOR, RECEIPT_DATE, TAX, SPECIAL)
        VALUES (:VENDOR, :RECEIPT_DATE, :TAX, :SPECIAL)
    )")){
        qWarning() << "Failed to prepare statement for saving receipt to receipt table:" << query.lastError().text();
        return false;
    }
    query.bindValue(":VENDOR", receipt->vendor);
    query.bindValue(":RECEIPT_DATE", receipt->date.toString("yyyy-MM-dd"));
    query.bindValue(":TAX", receipt->tax.price*100);
    query.bindValue(":SPECIAL", special);
    if(!query.exec()){
        qWarning() << "Failed to execute query for saving recipt into recipt table:" << query.lastError().text();
        return false;
    }

    int insertId = query.lastInsertId().toInt();
    if(id)
        *id = insertId;
    receipt->id = insertId;

    if(!query.prepare(R"(
        INSERT INTO RECEIPT_ITEMS (RECEIPT_ID, BRAND, QUANTITY, PRICE, SIZE, NAME, UNIT, CATEGORY)
        VALUES (:RECEIPT_ID, :BRAND, :QUANTITY, :PRICE, :SIZE, :NAME, :UNIT, :CATEGORY)
    )")){
        qWarning() << "Failed to prepare statement for inserting into receipt items table:" << query.lastError().text();
        return false;
    }

    for(int i=0; i<receipt->items.size(); i++){
        query.bindValue(":RECEIPT_ID", insertId);
        query.bindValue(":BRAND", receipt->items[i].brand);
        query.bindValue(":QUANTITY", receipt->items[i].quantity);
        query.bindValue(":PRICE", receipt->items[i].price*100);
        query.bindValue(":SIZE", receipt->items[i].size);
        query.bindValue(":NAME", receipt->items[i].name);
        query.bindValue(":UNIT", receipt->items[i].unit);
        query.bindValue(":CATEGORY", receipt->items[i].type.name);
        if(!query.exec()){
            qWarning() << "Failed to execute query for saving receipt int receipt items table:" << query.lastError().text();
            return false;
        }
        receipt->items[i].id = query.lastInsertId().toInt();
    }

    // for(auto item : receipt->items){
    //     query.bindValue(":RECEIPT_ID", insertId);
    //     query.bindValue(":BRAND", item.brand);
    //     query.bindValue(":QUANTITY", item.quantity);
    //     query.bindValue(":PRICE", item.price*100);
    //     query.bindValue(":SIZE", item.size);
    //     query.bindValue(":NAME", item.name);
    //     query.bindValue(":UNIT", item.unit);
    //     query.bindValue(":CATEGORY", item.type.name);
    //     if(!query.exec()){
    //         qWarning() << "Failed to execute query for saving receipt int receipt items table:" << query.lastError().text();
    //         return false;
    //     }
    //     item.id = query.lastInsertId().toInt();
    // }
    return true;
}

bool SqlDataManagement::doUpdateReceipt(const QSharedPointer<Recipt> receipt){
    QSqlQuery updateQuery(db);

    if(!updateQuery.prepare(R"(
        UPDATE RECEIPTS
        SET VENDOR = :VENDOR,
            RECEIPT_DATE = :RECEIPT_DATE,
            TAX = :TAX
        WHERE ID = :id
    )")){
        qWarning() << "Failed to prepare statement for updating receipt in receipt table:" << updateQuery.lastError().text();
        return false;
    }
    updateQuery.bindValue(":VENDOR", receipt->vendor);
    updateQuery.bindValue(":RECEIPT_DATE", receipt->date.toString("yyyy-MM-dd"));
    updateQuery.bindValue(":TAX", receipt->tax.price*100);
    if(!updateQuery.exec()){
        qWarning() << "Failed to execute query for saving recipt into recipt table:" << updateQuery.lastError().text();
        return false;
    }

    if(!updateQuery.prepare(R"(
        UPDATE RECEIPT_ITEMS
        SET BRAND = :BRAND,
            QUANTITY = :QUANTITY,
            PRICE = :PRICE,
            SIZE = :SIZE,
            NAME = :NAME,
            UNIT = :UNIT,
            CATEGORY = :CATEGORY
        WHERE ID = :ID
    )")){
        qWarning() << "Failed to prepare statement for inserting into receipt items table:" << updateQuery.lastError().text();
        return false;
    }

    QSqlQuery deleteQuery(db);
    if(!deleteQuery.prepare(R"(
        DELETE FROM RECEIPT_ITEMS
        WHERE ID = :ID
    )")){
        qWarning() << "Faled to prepare statement for deleting from receipt items table:" << deleteQuery.lastError().text();
        return false;
    }

    QSqlQuery insertQuery(db);
    if(!insertQuery.prepare(R"(
        INSERT INTO RECEIPT_ITEMS (RECEIPT_ID, BRAND, QUANTITY, PRICE, SIZE, NAME, UNIT, CATEGORY)
        VALUES (:RECEIPT_ID, :BRAND, :QUANTITY, :PRICE, :SIZE, :NAME, :UNIT, :CATEGORY)
    )")){
        qWarning() <<  "Failed to prepare statement for saving reciept item:" << insertQuery.lastError().text();
        return false;
    }

    for(int i=0; i<receipt->items.size(); i++){
        QSqlQuery& query = (receipt->items[i].status == UPDATED) ? updateQuery
                           : (receipt->items[i].status == NEW) ? insertQuery
                                                    : deleteQuery;
        if(receipt->items[i].status == UNCHANGED)
            continue;
        if(receipt->items[i].status == NEW)
            query.bindValue(":RECEIPT_ID", receipt->id);

        if(receipt->items[i].status != DELETED){
            query.bindValue(":BRAND", receipt->items[i].brand);
            query.bindValue(":QUANTITY", receipt->items[i].quantity);
            query.bindValue(":PRICE", receipt->items[i].price*100);
            query.bindValue(":SIZE", receipt->items[i].size);
            query.bindValue(":NAME", receipt->items[i].name);
            query.bindValue(":UNIT", receipt->items[i].unit);
            query.bindValue(":CATEGORY", receipt->items[i].type.name);
        }
        if(receipt->items[i].status != NEW)
            query.bindValue(":ID", receipt->items[i].id);

        if(!query.exec()){
            qWarning() << "Failed to execute query for updating receipts receipt items:" << query.lastError().text();
            return false;
        }

        if(receipt->items[i].status == NEW)
            receipt->items[i].id = query.lastInsertId().toInt();
    }

    // for(auto item : receipt->items){
    //     QSqlQuery& query = (item.status == UPDATED) ? updateQuery
    //                        : (item.status == NEW) ? insertQuery
    //                                                 : deleteQuery;
    //     if(item.status == UNCHANGED)
    //         continue;
    //     if(item.status == NEW)
    //         query.bindValue(":RECEIPT_ID", receipt->id);

    //     if(item.status != DELETED){
    //         query.bindValue(":BRAND", item.brand);
    //         query.bindValue(":QUANTITY", item.quantity);
    //         query.bindValue(":PRICE", item.price*100);
    //         query.bindValue(":SIZE", item.size);
    //         query.bindValue(":NAME", item.name);
    //         query.bindValue(":UNIT", item.unit);
    //         query.bindValue(":CATEGORY", item.type.name);
    //     }
    //     if(item.status != NEW)
    //         query.bindValue(":ID", item.id);

    //     if(!query.exec()){
    //         qWarning() << "Failed to execute query for updating receipts receipt items:" << query.lastError().text();
    //         return false;
    //     }

    //     if(item.status == NEW)
    //         item.id = query.lastInsertId().toInt();
    // }
    return true;
}

bool SqlDataManagement::doDeleteReceipt(const int id){
    QSqlQuery query(db);

    //receipt table
    if(!query.prepare("DELETE FROM RECEIPTS WHERE ID = :ID")){
        qWarning() << "Failed to prapare statement for deleting data from RECEIPTS table:" << query.lastError().text();
        return false;
    }
    query.bindValue(":ID", id);
    if(!query.exec()){
        qWarning() << "Failed to execute statement for deleting data from RECEIPTS table:" << query.lastError().text();
        return false;
    }

    //receipt items table
    if(!query.prepare("DELETE FROM RECEIPT_ITEMS WHERE RECEIPT_ID = :ID")){
        qWarning() << "Failed to prapare statement for deleting data from RECEIPT_ITEMS table:" << query.lastError().text();
        return false;
    }
    query.bindValue(":ID", id);
    if(!query.exec()){
        qWarning() << "Failed to execute statement for deleting data from RECEIPT_ITEMS table:" << query.lastError().text();
        return false;
    }

    return true;
}
