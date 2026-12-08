#ifndef RECIPTDIALOGITEM_H
#define RECIPTDIALOGITEM_H

#include <QWidget>
#include <QLineEdit>
#include "recipt.h"

namespace Ui {
class ReciptDialogItem;
}

class ReciptDialogItem : public QWidget
{
    Q_OBJECT

public:
    explicit ReciptDialogItem(const ReciptItem& data, QWidget *parent = nullptr);
    ~ReciptDialogItem();
    const QString getBrand();
    const QString getName();
    const int getQuantity();
    const double getSize();
    const float getPrice();
    const QString getUnit();
    const ExpenseCategory getType() const;
    const bool getEditable() const;
    void setEditable(const bool editable);
    void setItemStatus(const ItemStatus status);

signals:
    void removeItem();
    void priceUpdated();
    void updated(ReciptItem item);

private slots:
    void updatePrice();
    void updateQuantity();
    void updateSize();
    void updateName();
    void updateBrand();
    void updateType();

private:
    Ui::ReciptDialogItem *ui;
    ReciptItem item;
    bool editable;
    void expandLineEdit(QLineEdit* lineEdit);
};

#endif // RECIPTDIALOGITEM_H
