#ifndef VISDATAHELPER_H
#define VISDATAHELPER_H

#include <QMap>

QMap<QString, float> getMonthData(const int& year, const QString& month, const QString& dataFile);

#endif // VISDATAHELPER_H
