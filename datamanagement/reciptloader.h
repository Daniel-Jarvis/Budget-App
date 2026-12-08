#ifndef RECIPTLOADER_H
#define RECIPTLOADER_H

#include "../expense/recipt.h"
#include <QTextStream>
#include <QSharedPointer>

QSharedPointer<AmortizedRecipt> loadAmortizedRecipt(QTextStream& in);
QSharedPointer<RecurringRecipt> loadRecurringRecipt(QTextStream &in);
ReciptItem loadLine(const QStringList& itemData);

#endif // RECIPTLOADER_H
