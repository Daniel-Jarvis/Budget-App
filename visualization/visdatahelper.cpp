#include "visdatahelper.h"
#include "../datamanagement/datamanagement.h"
#include <QFile>
#include <QDebug>

QMap<QString, float> getMonthData(const int &year, const QString &month, const QString &dataFile){
    QMap<QString, float> dataMap;

    QString path = DataManagement::getDataFilePath(year, month, dataFile);
    QFile file(path);
    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        qWarning() << "Can't read data file" << year << month << dataFile;
        return dataMap;
    }
    QTextStream in(&file);

    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList parts = line.split(",");
    }

    return dataMap;
}
