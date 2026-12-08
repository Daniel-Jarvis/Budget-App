#include "mainwindow.h"
#include "expense/recipt.h"
#include "expense/budget.h"
#include "datamanagement/sqldatamanagement.h"

#include <QApplication>
#include <QFileDialog>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/icons/logo.png"));

    QString dataDirectory = SqlDataManagement::getBaseDir();
    while(dataDirectory.isEmpty()){
        dataDirectory = QFileDialog::getExistingDirectory(nullptr, "Select A Location To Save Data");
        SqlDataManagement::setBaseDir(dataDirectory);
    }

    if(!SqlDataManagement::initialized()){
        qCritical() << "Failed to initialize the database. I am die, thank you forever.";
        return 1;
    }

    // qInfo() << "Transferring expense catagories";
    // SqlDataManagement::transferCategories();
    // qInfo() << "Transferring amortized receipts";
    // SqlDataManagement::transferAmortizedReceipts();
    // qInfo() << "Transferring recurring receipts";
    // SqlDataManagement::transferRecurringReceipts();
    // qInfo() << "Transferring receipts";
    // SqlDataManagement::transferRegularReceipts();
    // qInfo() << "Transferring budgets";
    // SqlDataManagement::transferBudgets();

    qRegisterMetaType<Recipt>("Recipt");
    qRegisterMetaType<Budget>("Budget");

    MainWindow w;
    w.show();
    return a.exec();
}
