#ifndef AMORTIZEDRECIPTDISPLAYITEM_H
#define AMORTIZEDRECIPTDISPLAYITEM_H

#include <QPushButton>
#include <QSharedPointer>
#include "../recipt.h"
#include "../../dataholder.h"

class AmortizedDisplayItem : public QPushButton, public DataHolder
{
    Q_OBJECT
public:
    AmortizedDisplayItem(QSharedPointer<AmortizedRecipt> recipt, QWidget* parent = nullptr);
    QSharedPointer<AmortizedRecipt> getRecipt() const;
    QVariant getData() const override;

private:
    QSharedPointer<AmortizedRecipt> recipt;
};

#endif // AMORTIZEDRECIPTDISPLAYITEM_H
