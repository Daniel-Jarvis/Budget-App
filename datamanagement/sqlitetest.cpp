#include "sqlitetest.h"
#include <QDebug>

SQLiteTest::SQLiteTest() {}

void SQLiteTest::creation(){

    //opens a db, creates it is it doesn't exist
    int rc = sqlite3_open("D:\\budgeting\\testdb.db", &db);
    if(rc != SQLITE_OK){
        qCritical() << "Failed to open the database D:\\budgeting\\testdb.db";
        return;
    }

    qInfo() << "Database opened";
}

void SQLiteTest::close(){
    sqlite3_close(db);
    qInfo() << "Database closed";
}

void SQLiteTest::tables(){
    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            age INTEGER
        );
    )";
    char* errorMsg = nullptr;

    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errorMsg); //what are the nullptrs
    if(rc != SQLITE_OK){
        qCritical() << "SQL error on creating table:" << errorMsg;
        sqlite3_free(errorMsg);
    } else {
        qInfo() << "Created a table.";
    }
}




void SQLiteTest::basicInsertion(){
    const char* sql = R"(
            INSERT INTO users (name, age) VALUES ('Alice', 30);
        )";

    char* errorMsg = nullptr;

    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &errorMsg);
    if(rc != SQLITE_OK){
        qCritical() << "SQL error while inserting user:" << errorMsg;
    } else {
        qInfo() << "added user";
    }
}

void SQLiteTest::preparedStatement(){
    // SQL types:
        // NULL: sqlite3_bind_null()
        // INTEGER: sqlite3_bind_int(), sqlite3_bind_int64()
        // REAL: sqlite3_bind_double()
        // TEXT: sqlite3_bind_text()
        // BLOB: sqlite3_bind_blob()

    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT INTO users (name, age) VALUES (?, ?)";
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr); //what is the return, what does everything mean
    sqlite3_bind_text(stmt, 1, "Bob", -1, SQLITE_STATIC); //what does everything mean
    // should use SQLITE_TANSIENT so a new copy is used which is safer
    sqlite3_bind_int(stmt, 2, 16);
    int rc = sqlite3_step(stmt);
    if(rc != SQLITE_DONE){
        qCritical() << "Insertion failed:" << sqlite3_errmsg(db);
        return;
    }

    rc = sqlite3_finalize(stmt);
    if(rc != SQLITE_OK){
        qCritical() << "Finalization failed" << sqlite3_errmsg(db);
        return;
    }
}

void SQLiteTest::selection(){
    // SQL types:
        // INTEGER: sqlite3_column_int(), sqlite3_column_int64()
        // REAL: sqlite3_column_double()
        // TEXT: sqlite3_column_text()
        // BLOB: sqlite3_column_blob()
    sqlite3_stmt* stmt = nullptr;

    const char* sql = R"(
            SELECT *
            FROM users
            WHERE age >= ?
        )";

    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, 18);

    while(sqlite3_step(stmt) == SQLITE_ROW){
        int id = sqlite3_column_int(stmt, 0);
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        int age = sqlite3_column_int(stmt, 2);

        qInfo() << "ID:" << id << "Name:" << name << "Age:" << age;
    }

    sqlite3_finalize(stmt);

    //Null checking
    // if(sqlite3_column_type(stmt, 2) == SQLITE_NULL) ...
}

void SQLiteTest::updating(){
    const char* sql = R"(
        UPDATE users
        SET age = ?
        WHERE id = ?
    )";

    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
    sqlite3_bind_int(stmt, 1, 31);
    sqlite3_bind_int(stmt, 2, 1);

    if(sqlite3_step(stmt) != SQLITE_DONE){
        qCritical() << "Failed to update data.";
    }

    sqlite3_finalize(stmt);
    qInfo() << "Updated data.";
}
