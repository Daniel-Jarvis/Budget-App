#include "qtsql.h"

// QSqlDatabase — represents a database connection.
// QSqlQuery — executes SQL statements.
// QSqlError — gives you information when something goes wrong.
// QSqlRecord — represents the structure/data of a database record.
// QSqlTableModel, QSqlQueryModel, etc. — optional higher-level models, particularly useful with Qt's Model/View system.

QtSql::QtSql() {}

void QtSql::open(){
    db.setDatabaseName("D:/budgeting/testdb.db");//specify the database if not exists it's created
    if(!db.open()){
        qCritical() << "Failed to open database: " << db.lastError().text();
        qCritical() << "Full error: " << db.lastError();
        return;
    }
    qInfo() << "Opened database";
}

void QtSql::close(){
    db.close();
    qInfo() << "Closed database";
}

void QtSql::tables(){
    QSqlQuery query;
    if(!query.exec(R"(
        CREATE TABLE CARS(
        ID INTEGER PRIMARY KEY AUTOINCREMENT,
        BRAND TEXT NOT NULL,
        MAXSPEED INTEGER
        )
    )")){
        qCritical() << "Failed to create table: " << query.lastError().text();
        return;
    }

    qInfo() << "Created table \"CARS\"";
}

void QtSql::insertion(){
    QSqlQuery query;
    if(!query.exec(R"(
        INSERT INTO CARS (BRAND, MAXSPEED)
        VALUES ('Toyota Corolla', 160)
    )")){
        qCritical() << "Failed to run insertion: " << query.lastError().text();
        return;
    }

    qInfo() << "Inserted new data into table CARS";
}

void QtSql::preparation(){
    QSqlQuery query;
    query.prepare(R"(
        INSERT INTO CARS (BRAND, MAXSPEED)
        VALUES (:brand, :maxspeed)
    )");

    query.bindValue(":brand", "Hyundai Tucson");
    query.bindValue(":maxspeed", 140);

    if(!query.exec()){
        qCritical() << "Failed to run insertion: " << query.lastError().text();
        return;
    }
    qInfo() << "Inserted prepared data into table CARS";
}

void QtSql::read(){
    QSqlQuery query;
    if(!query.exec("SELECT * FROM CARS")){
        qCritical() << "Failed to read from database: " << query.lastError().text();
        return;
    }

    while(query.next()){
        int id = query.value("ID").toInt();
        QString brand = query.value("BRAND").toString();
        int maxspeed = query.value("MAXSPEED").toInt();
        qInfo() << id << brand << maxspeed;
    }
}

void QtSql::update(){
    QSqlQuery query;
    query.prepare(R"(
        UPDATE CARS
        SET MAXSPEED = :maxspeed
        WHERE ID = :id
    )");

    query.bindValue(":maxspeed", 180);
    query.bindValue(":id", 1);

    if(!query.exec()){
        qCritical() << "Failed to updated record:" << query.lastError().text();
        return;
    }

    qInfo() << "Updated record";
}

void QtSql::deletion(){
    QSqlQuery query;

    if(!query.prepare(R"(
        DELETE FROM CARS
        WHERE ID  = :id
    )")){
        qCritical() << "failed to prepare statement:" << query.lastError().text();
        return;
    }

    query.bindValue(":id", 2);

    if(!query.exec()){
        qCritical() << "Failed to delete record:" << query.lastError().text();
        return;
    }

    qInfo() << "Record deleted";
}

void QtSql::insertionId(){
    QSqlQuery query;

    if(!query.prepare(R"(
        INSERT INTO CARS (BRAND, MAXSPEED)
        VALUES (:brand, :maxspeed)
    )")){
        qCritical() << "Failed to prepare statement:" << query.lastError().text();
        return;
    }

    query.bindValue(":brand", "Honda Civic");
    query.bindValue(":maxspeed", 180);

    if(!query.exec()){
        qCritical() << "Failed to insert record:" << query.lastError().text();
        return;
    }

    qInfo() << "Interted record with ID:" << query.lastInsertId().toInt();
}

void QtSql::transactions(){
    if(!db.transaction()){
        qCritical() << "Could not start transaction";
        return;
    }

    QSqlQuery query;
    if(!query.prepare(R"(
        INSERT INTO CARS (BRAND, MAXSPEED)
        VALUES (:brand, :maxspeed)
    )")){
        qCritical() << "Could not prepare statement:" << query.lastError().text();
        db.rollback();
        return;
    }

    query.bindValue(":brand", "testcar");
    query.bindValue(":maxspeed", -1);

    if(!query.exec()){
        db.rollback();
        qCritical() << "Failed to insert record:" << query.lastError().text();
        return;
    }

    if(!db.commit()){
        qCritical() << "Failed to commit transaction:" << db.lastError().text();
        return;
    }

    qInfo() << "Transaction committed, record inserted.";
}

void QtSql::foreignkeys(){
    QSqlQuery query;
    if(!query.exec(R"(
        CREATE TABLE IF NOT EXISTS PARTS(
            ID INTEGER PRIMARY KEY,
            CARID INTEGER NOT NULL,
            NAME TEXT NOT NULL,
            FOREIGN KEY (CARID)
                REFERENCES CARS(ID)
        )
    )")){
        qCritical() << "Failed to create table with foreign key:" << query.lastError().text();
        return;
    }

    qInfo() << "Created table with foreign key";

    if(!query.exec(R"(
        INSERT INTO PARTS (CARID, NAME)
        VALUES (1, 'Doors')
    )")){
        qCritical() << "Failed to insert record into parts table";
        return;
    }

    qInfo() << "Inserted record into parts table";
}

void QtSql::joining(){
    QSqlQuery query(db);
    query.exec("PRAGMA foreign_keys = ON");

    if(!query.exec(R"(
        SELECT * FROM CARS
    )")){
        qCritical() << "Failed to run select on CARS";
        return;
    }
    qInfo() << "Printing Cars";
    while(query.next()){
        qInfo() << query.value("ID").toInt() << query.value("BRAND").toString() << query.value("MAXSPEED").toInt();
    }

    if(!query.exec(R"(
        SELECT * FROM PARTS WHERE CARID = 1
    )")){
        qCritical() << "Failed to run select on PARTS";
        return;
    }
    qInfo() << "Printing Parts";
    while(query.next()){
        qInfo() << query.value("ID").toInt() << query.value("CARID").toInt() << query.value("NAME").toString();
    }


    if(!query.prepare(R"(
        SELECT CARS.BRAND, PARTS.NAME
        FROM CARS
        JOIN PARTS ON PARTS.CARID = CARS.ID
        WHERE CARS.ID = 1
    )")){
        qCritical() << "Failed to prepare statement" << query.lastError().text();
        return;
    }

    if(!query.exec()){
        qCritical() << "Failed to run joined selection";
        return;
    }
    qInfo() << "Printing join";

    while(query.next()){
        qInfo() << query.value("BRAND").toString() <<query.value("NAME").toString();
    }
}













