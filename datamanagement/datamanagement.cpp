#include "datamanagement.h"
#include "reciptloader.h"
#include "../expense/expensecategorymanager.h"
#include "../expense/expensecategorywrapper.h"
#include <QFile>
#include <QDir>
#include <QDebug>
#include <QCoreApplication>
#include <QMetaEnum>

QString DataManagement::getBaseDir(){
    return get().getBaseDirImpl();
}

void DataManagement::setBaseDir(const QString& baseDir){
    get().setBaseDirImpl(baseDir);
}

QString DataManagement::getBackupDir(){
    return get().getBackupDirImpl();
}

void DataManagement::setBackupDir(const QString &backupDir){
    get().setBackupDirImpl(backupDir);
}

BackupWorker* DataManagement::getBackupWorker(){
   return get().getBackupWorkerImpl();
}

QList<int> DataManagement::getAvailableYears(){
    return get().getAvailableYearsImpl();
}

QList<QString> DataManagement::getAvailableMonthsInYear(const int year){
    return get().getAvailableMonthsInYearImpl(year);
}

QString DataManagement::getDataFilePath(const int year, const QString &month, const QString &dataFileName){
    return get().getDataFilePathImpl(year, month, dataFileName);
}

QMap<ExpenseCategory, float> DataManagement::getExpenseData(const int year, const QString &month){
    return get().getExpenseDataImpl(year, month);
}

QList<QSharedPointer<Recipt> > DataManagement::getReceipts(const int year, const QString &month){
    return get().getReceiptsImpl(year, month);
}


QSharedPointer<Budget> DataManagement::getBudget(const int year, const QString &month){
    return get().getBudgetImpl(year, month);
}

QList<QSharedPointer<AmortizedRecipt> > DataManagement::getActiveAmortizedRecipts(){
    return get().getActiveAmortizedReciptsImpl();
}

void DataManagement::saveActiveAmortizedRecipt(QSharedPointer<AmortizedRecipt>& recipt){
    get().saveActiveAmortizedReciptImpl(recipt);
}

void DataManagement::removeActiveAmortizedRecipt(QSharedPointer<AmortizedRecipt>& recipt){
    get().removeActiveAmortizedReciptImpl(recipt);
}

QList<QSharedPointer<AmortizedRecipt> > DataManagement::getHistoricAmortizedRecipts(){
    return get().getHistoricAmortizedReciptsImpl();
}

void DataManagement::saveHistoricAmortizedRecipt(QSharedPointer<AmortizedRecipt>& recipt){
    get().saveHistoricAmortizedReciptImpl(recipt);
}

void DataManagement::saveRecurringRecipt(QSharedPointer<RecurringRecipt> &recipt){
    get().saveRecurringReciptImpl(recipt);
}

QList<QSharedPointer<RecurringRecipt> > DataManagement::getRecurringRecipts(){
    return get().getRecurringReciptsImpl();
}

void DataManagement::saveData(const QList<QSharedPointer<SaveableData> > &dataToSave, int year, int month, QString filename){
    get().saveDataImpl(dataToSave, year, month, filename);
}

DataManagement::DataManagement() {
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

DataManagement& DataManagement::get(){
    static DataManagement instance;
    return instance;
}

QString DataManagement::getBaseDirImpl() const{
    return baseDir;
}

void DataManagement::setBaseDirImpl(const QString& baseDir){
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

QString DataManagement::getBackupDirImpl() const{
    return backupDir;
}

void DataManagement::setBackupDirImpl(const QString &backupDir){
    this->backupDir = backupDir;

    QFile file(QCoreApplication::applicationDirPath() + "/launchproperties.txt");
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
        qWarning() << "Failed to write to the launch properties file.";
    }
    QTextStream out(&file);
    out << baseDir << "\n";
    out << backupDir;

    file.close();
}

BackupWorker* DataManagement::getBackupWorkerImpl() const{
    return new BackupWorker(baseDir, backupDir);
}

QList<int> DataManagement::getAvailableYearsImpl() const{
    QList<int> years;

    QDir source(baseDir);
    if(!source.exists()){
        qDebug() << baseDir << "does not exist.";
        return years;
    }

    QStringList dirs = source.entryList(QDir::Dirs);
    for(const QString& dir : dirs){
        bool ok;
        int year = dir.toInt(&ok);
        if(ok)
            years.append(year);
    }

    return years;
}

QList<QString> DataManagement::getAvailableMonthsInYearImpl(const int year) const{
    QList<QString> months;

    QDir source(baseDir + "\\" + QString::number(year));
    if(!source.exists()){
        qDebug() << baseDir << "does not exist.";
        return months;
    }

    QStringList dirs = source.entryList(QDir::Dirs);
    for(const QString& dir : dirs){
        if(dir == "." || dir == "..")
            continue;
        months.append(dir);
    }

    return months;
}

QString DataManagement::getDataFilePathImpl(const int year, const QString &month, const QString &dataFileName) const{
    return QString("%1\\%2\\%3\\%4").arg(baseDir, year).arg(month, dataFileName);
}

QMap<ExpenseCategory, float> DataManagement::getExpenseDataImpl(const int year, const QString &month) const{
    QMap<ExpenseCategory, float> map;

    QFile file(baseDir + "\\" + QString::number(year) + "\\" + month + "\\expenses.csv");
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        qWarning() << "Failed to open expense file for year:" << year << "month:" << month;
        return map;
    }


    QTextStream in(&file);
    do {
        QString line = in.readLine();
        QStringList itemData = line.split(",");
        float price = itemData.at(5).toFloat();
        ExpenseCategory category = ExpenseCategoryManager::getCategory(itemData.at(9));

        map[category] += price;

    } while (!in.atEnd());

    file.close();


    return map;
}

QList<QSharedPointer<Recipt> > DataManagement::getReceiptsImpl(const int year, const QString &month){
    QList<QSharedPointer<Recipt>> receipts;

    QFile file(baseDir + "/" + QString::number(year) + "/" + month + "/expenses.csv");
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        qWarning() << "failed to open monthly expense file: " << file.fileName();
        return receipts;
    }

    QTextStream in(&file);

    QSharedPointer<Recipt> reciptData;
    int reciptId = -1;

    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList itemData = line.split(",");
        itemData = line.split(",");
        int itemId = itemData.at(0).toInt();
        if(reciptId != itemId){
            if(reciptData)
                receipts.append(reciptData);

            reciptData = QSharedPointer<Recipt>::create();

            reciptId = itemId;
            reciptData->id = reciptId;
            reciptData->vendor = itemData.at(1);
            reciptData->date = QDate::fromString(itemData.at(2));
        }

        ReciptItem item = loadLine(itemData);
        if(item.type.name == "Taxes")
            reciptData->tax = item;
        else
            reciptData->items.append(item);
    }
    if(reciptData)
        receipts.append(reciptData);

    file.close();

    return receipts;
}

QSharedPointer<Budget> DataManagement::getBudgetImpl(const int year, const QString &month) const{
    QSharedPointer<Budget> budget;

    QFile file(baseDir + "/" + QString::number(year) + "/" + month + "/budget.csv");
    if(!file.exists())
        return budget;

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        qWarning() << "could not open file:" << file.fileName();
        return budget;
    }

    //load the budget
    budget = QSharedPointer<Budget>::create();
    budget->year = year;
    QLocale locale;
    QDate date = locale.toDate(month + " 2026", "MMMM yyyy");
    budget->month = date.month();
    QTextStream in(&file);
    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList parts = line.split(",");
        ExpenseCategory category = ExpenseCategoryManager::getCategory(parts.at(0));
        float amount = parts.at(1).toFloat();
        budget->budgetMap[category] = amount;
    }
    return budget;
}

QList<QSharedPointer<AmortizedRecipt>> DataManagement::getActiveAmortizedReciptsImpl() const{
    QList<QSharedPointer<AmortizedRecipt>> recipts;
    QString path = baseDir + "\\amortized\\active";
    QDir dir(path);
    if(!dir.exists()){
        dir.mkdir(path);
    }

    auto entries = dir.entryList();
    recipts.reserve(entries.count());
    for(auto it = entries.begin(); it != entries.end(); it++){
        if(*it == "." || *it == "..")
            continue;

        QString filename = path + "\\" + *it;
        QFile reciptFile(filename);
        if(!reciptFile.open(QIODevice::ReadOnly | QIODevice::Text)){
            qWarning() << "Could not open active amortized recipt file" << *it;
            continue;
        }

        QTextStream in(&reciptFile);

        recipts.append(loadAmortizedRecipt(in));
    }
    return recipts;
}

void DataManagement::saveActiveAmortizedReciptImpl(QSharedPointer<AmortizedRecipt>& recipt) const{
    QString dirPath = baseDir + "\\amortized\\active\\";
    QDir dir(dirPath);
    if(!dir.exists())
        dir.mkpath(dirPath);

    QString filePath = dirPath + recipt->vendor + "-" + recipt->date.toString("yyyyMMdd") + ".csv";
    QFile file(filePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
        qWarning() << "Failed to write to the active amortized recipt" << filePath;
        return;
    }
    QTextStream out(&file);
    out << recipt->toString();

    file.close();
}

void DataManagement::removeActiveAmortizedReciptImpl(QSharedPointer<AmortizedRecipt>& recipt) const{
    QString filePath = baseDir + "\\amortized\\active\\" + recipt->vendor + "-" + recipt->date.toString("yyyyMMdd") + ".csv";
    QFile::remove(filePath);
}

QList<QSharedPointer<AmortizedRecipt> > DataManagement::getHistoricAmortizedReciptsImpl() const{
    QList<QSharedPointer<AmortizedRecipt>> recipts;
    QString path = baseDir + "\\amortized\\historic";
    QDir dir(path);
    if(!dir.exists()){
        dir.mkdir(path);
    }

    auto entries = dir.entryList();
    recipts.reserve(entries.count());
    for(auto it = entries.begin(); it != entries.end(); it++){
        if(*it == "." || *it == "..")
            continue;

        QString filename = path + "\\" + *it;
        QFile reciptFile(filename);
        if(!reciptFile.open(QIODevice::ReadOnly | QIODevice::Text)){
            qWarning() << "Could not open historic amortized recipt file" << *it;
            continue;
        }

        QTextStream in(&reciptFile);
        recipts.append(loadAmortizedRecipt(in));

    }
    return recipts;
}

void DataManagement::saveHistoricAmortizedReciptImpl(QSharedPointer<AmortizedRecipt>& recipt) const{
    QString dirPath = baseDir + "\\amortized\\historic\\";
    QDir dir(dirPath);
    if(!dir.exists())
        dir.mkpath(dirPath);

    QString filePath = dirPath + recipt->vendor + "-" + recipt->date.toString("yyyyMMdd") + ".csv";
    QFile file(filePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
        qWarning() << "Failed to write to the file" << filePath;
        return;
    }
    QTextStream out(&file);
    out << recipt->toString();

    file.close();
}

void DataManagement::saveRecurringReciptImpl(QSharedPointer<RecurringRecipt> &recipt) const{
    QString dirPath = baseDir + "\\recurring\\";
    QDir dir(dirPath);
    if(!dir.exists())
        dir.mkpath(dirPath);

    QString filePath;
    QTextStream stream(&filePath);
    stream << dirPath << recipt->vendor << "-" << recipt->date.toString("yyyyMMdd") << "-"
           << QString::number(recipt->recurrenceDelay) << recipt->periodType << ".csv";
    QFile file(filePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
        qWarning() << "Failed to write to the file" << filePath;
        return;
    }
    QTextStream out(&file);
    out << recipt->toString();

    file.close();
}

QList<QSharedPointer<RecurringRecipt> > DataManagement::getRecurringReciptsImpl() const{
    QList<QSharedPointer<RecurringRecipt>> recipts;
    QString path = baseDir + "\\recurring\\";
    QDir dir(path);
    if(!dir.exists()){
        dir.mkdir(path);
    }

    auto entries = dir.entryList();
    recipts.reserve(entries.count());
    for(auto it = entries.begin(); it != entries.end(); it++){
        if(*it == "." || *it == "..")
            continue;

        QString filename = path + "\\" + *it;
        QFile reciptFile(filename);
        if(!reciptFile.open(QIODevice::ReadOnly | QIODevice::Text)){
            qWarning() << "Could not open recurring recipt file" << *it;
            continue;
        }

        QTextStream in(&reciptFile);

        recipts.append(loadRecurringRecipt(in));
    }
    return recipts;
}

void DataManagement::saveDataImpl(const QList<QSharedPointer<SaveableData> > &dataToSave, int year, int month, QString filename) const{
    QLocale locale;
    QString dirName = baseDir + seperator + QString::number(year) + seperator + locale.monthName(month);
    QDir dir(dirName);
    if(!dir.exists())
        dir.mkpath(dirName);

    QString filePath = dirName + seperator + filename;
    QFile file(dirName + seperator + filename);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
        qWarning() << "couldn't open file" << filePath;
        return;
    }

    QTextStream out(&file);
    for(auto it = dataToSave.begin(); it != dataToSave.end(); it++){
        out << (*it)->toString();
    }
    file.close();
}
