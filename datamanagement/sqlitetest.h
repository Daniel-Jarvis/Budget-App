#ifndef SQLITETEST_H
#define SQLITETEST_H
#include <sqlite3.h>

class SQLiteTest
{
public:
    SQLiteTest();
    void creation();
    void close();
    void tables();
    void basicInsertion();
    void preparedStatement();
    void selection();
    void updating();

private:
    sqlite3* db;
};

#endif // SQLITETEST_H
