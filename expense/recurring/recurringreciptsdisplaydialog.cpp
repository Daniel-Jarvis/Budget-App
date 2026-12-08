#include "recurringreciptsdisplaydialog.h"
#include "ui_recurringreciptsdisplaydialog.h"
#include "recurringreciptmanager.h"
#include "recurringdisplayitem.h"
#include "../../dataeditdialog.h"

RecurringReciptsDisplayDialog::RecurringReciptsDisplayDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RecurringReciptsDisplayDialog){
    ui->setupUi(this);
    setWindowTitle("Recurring Recipts");

    connect(ui->createButton, &QPushButton::clicked, this, &RecurringReciptsDisplayDialog::createRecipt);
    connect(ui->closeButton, &QPushButton::clicked, this, &RecurringReciptsDisplayDialog::close);

    auto existingRecipts = RecurringReciptManager::getRecipts();
    for(auto it = existingRecipts.begin(); it != existingRecipts.end(); it++){
        addRecipt(*it);
    }
}

RecurringReciptsDisplayDialog::~RecurringReciptsDisplayDialog(){
    delete ui;
}

QList<QSharedPointer<RecurringRecipt> > RecurringReciptsDisplayDialog::getNewRecipts(){
    return newRecipts;
}

void RecurringReciptsDisplayDialog::closeDialog(){
    accept();
}

void RecurringReciptsDisplayDialog::createRecipt(){
    QSharedPointer<RecurringRecipt> data = QSharedPointer<RecurringRecipt>::create();
    data->date = QDate::currentDate();
    data->id = -1;
    DataEditDialog dlg(data);
    if(displayDialog(data) == QDialog::Accepted && validateRecipt(data)){
        addRecipt(data);
        RecurringReciptManager::addRecipt(data);
        newRecipts.append(data);
    }
}

void RecurringReciptsDisplayDialog::showRecipt(){
    RecurringDisplayItem* item = qobject_cast<RecurringDisplayItem*>(sender());
    QSharedPointer<RecurringRecipt> original = item->getRecipt();
    QSharedPointer<RecurringRecipt> dataCopy = QSharedPointer<RecurringRecipt>(new RecurringRecipt(*original));
    if(displayDialog(dataCopy) == QDialog::Accepted){
        original->items = dataCopy->items;
        original->tax = dataCopy->tax;
    }
}

int RecurringReciptsDisplayDialog::displayDialog(QSharedPointer<RecurringRecipt> data){
    DataEditDialog dlg(data);
    return dlg.exec();
}

void RecurringReciptsDisplayDialog::addRecipt(QSharedPointer<RecurringRecipt> data){
    RecurringDisplayItem* newItem = new RecurringDisplayItem(data);
    ui->itemsLayout->addWidget(newItem);
    connect(newItem, &QPushButton::clicked, this, &RecurringReciptsDisplayDialog::showRecipt);
}

bool RecurringReciptsDisplayDialog::validateRecipt(QSharedPointer<RecurringRecipt> recipt) const{
    return recipt->recurrenceDelay > 0 && !recipt->vendor.isEmpty() && !recipt->items.isEmpty();
}
