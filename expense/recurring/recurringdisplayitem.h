#ifndef RECURRINGDISPLAYITEM_H
#define RECURRINGDISPLAYITEM_H

#include <QPushButton>
#include <QSharedPointer>
#include "../recipt.h"
#include "../../dataholder.h"

class RecurringDisplayItem : public QPushButton, public DataHolder
{
    Q_OBJECT
public:
    RecurringDisplayItem(QSharedPointer<RecurringRecipt> recipt, QWidget* parent = nullptr);
    QSharedPointer<RecurringRecipt> getRecipt() const;
    QVariant getData() const override;

private:
    QSharedPointer<RecurringRecipt> recipt;
};

#endif // RECURRINGDISPLAYITEM_H
