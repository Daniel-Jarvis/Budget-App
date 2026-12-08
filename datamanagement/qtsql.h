#ifndef QTSQL_H
#define QTSQL_H
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

class QtSql
{
public:
    QtSql();
    void open();
    void close();
    void tables();
    void insertion();
    void preparation();
    void read();
    void update();
    void deletion();
    void insertionId();
    void transactions();
    void foreignkeys();
    void joining();

private:
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");//create database connection using sqlite driver
};

#endif // QTSQL_H
