#ifndef BASERECIPTDISPLAYWIDGET_H
#define BASERECIPTDISPLAYWIDGET_H

#include "recipt.h"
#include "reciptdialogitem.h"
#include "../datadisplaywidget.h"
#include <QLineEdit>
#include <QDateEdit>
#include <QPushButton>
#include <QLabel>

class BaseReciptDisplayWidget : public DataDisplayWidget
{
    Q_OBJECT
public:
    explicit BaseReciptDisplayWidget(QWidget* parent = nullptr);
    ~BaseReciptDisplayWidget();
    void setData(QSharedPointer<SaveableData> data) override;
    void setEditable(const bool editable) override;

protected:
    void initialize();
    virtual void updateData() override;
    virtual void finalizeData() override;
    virtual void doInitialize() = 0;
    virtual QPushButton* getAddItemButton() const = 0;
    virtual QLineEdit* getStoreEdit() const = 0;
    virtual QDateEdit* getDateEdit() const = 0;
    virtual QLineEdit* getTaxesEdit() const = 0;
    virtual QLabel* getSubtotalDisplay() const = 0;
    virtual QLabel* getTotalDisplay() const = 0;
    virtual QWidget* getItemsWidget() const = 0;
    virtual QSharedPointer<Recipt> getRecipt() const = 0;
    QList<ReciptDialogItem*> items;
    Recipt editingReceiptData;

private slots:
    void createReciptItem();
    void addReciptItem(const ReciptItem& recpitItem = ReciptItem());
    void updateStore();
    void updateDate();
    void updateTaxes();
    void updatedReciptItem(ReciptItem newItem);
    void removeReciptItem();
    void updateSubtotal();

private:
    void updateTotal();
};

#endif // BASERECIPTDISPLAYWIDGET_H
