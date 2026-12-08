#include "amortizedreciptsdisplaydialog.h"
#include "ui_amortizedreciptsdisplaydialog.h"
#include "../../dataeditdialog.h"
#include "amortizedreciptdisplayitem.h"
#include "amortizedreciptmanager.h"
#include <QSharedPointer>

AmortizedReciptsDisplayDialog::AmortizedReciptsDisplayDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AmortizedReciptsDisplayDialog){
    ui->setupUi(this);
    setWindowTitle("Amortized Recipts");

    connect(ui->closeButton, &QPushButton::clicked, this, &AmortizedReciptsDisplayDialog::closeDialog);
    connect(ui->newReciptButton, &QPushButton::clicked, this, &AmortizedReciptsDisplayDialog::createRecipt);
    connect(ui->historicReciptsButton, &QPushButton::clicked, this, &AmortizedReciptsDisplayDialog::toggleHistoricRecipts);

    activeRecipts = AmortizedReciptManager::getRecipts();
    for(auto data = activeRecipts.begin(); data != activeRecipts.end(); data++){
        addRecipt(*data);
    }

    if(historicRecipts.isEmpty()){
        ui->historicReciptsLabel->setVisible(false);
        ui->historicReciptsLine->setVisible(false);
    }


}

AmortizedReciptsDisplayDialog::~AmortizedReciptsDisplayDialog(){
    delete ui;
}

QList<QSharedPointer<AmortizedRecipt>> AmortizedReciptsDisplayDialog::getNewRecipts() const{
    return newRecipts;
}

void AmortizedReciptsDisplayDialog::closeDialog(){
    accept();
}

void AmortizedReciptsDisplayDialog::createRecipt(){
    QSharedPointer<AmortizedRecipt> data = QSharedPointer<AmortizedRecipt>::create();
    data->date = QDate::currentDate();
    data->id = -1;
    DataEditDialog dlg(data);
    if(displayDialog(data, true) == QDialog::Accepted && validateRecipt(data)){
        qInfo() << "created new recipt";

        addRecipt(data);
        AmortizedReciptManager::addRecipt(data);
        activeRecipts.append(data);
        newRecipts.append(data);
    }
}

void AmortizedReciptsDisplayDialog::toggleHistoricRecipts(){
    showingHistoric = !showingHistoric;
    ui->historicReciptsLabel->setVisible(showingHistoric);
    ui->historicReciptsLine->setVisible(showingHistoric);
    if(!showingHistoric){
        ui->historicReciptsButton->setText("Show Historic Recipts");
        while(QLayoutItem* item= ui->historicReciptsLayout->takeAt(0)){
            if(QWidget* widget = item->widget())
                widget->deleteLater();
            delete item;
        }
    } else {
        ui->historicReciptsButton->setText("Hide Historic Recipts");
        AmortizedReciptManager::loadHistoricRecipts();
        historicRecipts = AmortizedReciptManager::getHistoricRecipts();
        for(auto data = historicRecipts.begin(); data != historicRecipts.end(); data++){
            addHistoricRecipt(*data);
        }
    }
}

void AmortizedReciptsDisplayDialog::showRecipt(){
    AmortizedDisplayItem* item = qobject_cast<AmortizedDisplayItem*>(sender());
    displayDialog(item->getRecipt(), false);
}

int AmortizedReciptsDisplayDialog::displayDialog(QSharedPointer<AmortizedRecipt> data, bool editable){
    DataEditDialog dlg(data);
    dlg.setEditable(editable);
    return dlg.exec();
}

void AmortizedReciptsDisplayDialog::addHistoricRecipt(QSharedPointer<AmortizedRecipt> data){
    AmortizedDisplayItem* newItem = new AmortizedDisplayItem(data);
    connect(newItem, &QPushButton::clicked, this, &AmortizedReciptsDisplayDialog::showRecipt);
    ui->historicReciptsLayout->addWidget(newItem);
}

void AmortizedReciptsDisplayDialog::addRecipt(QSharedPointer<AmortizedRecipt> data){
    AmortizedDisplayItem* newItem = new AmortizedDisplayItem(data);
    connect(newItem, &QPushButton::clicked, this, &AmortizedReciptsDisplayDialog::showRecipt);
    ui->activeReciptsLayout->addWidget(newItem);
}

bool AmortizedReciptsDisplayDialog::validateRecipt(const QSharedPointer<AmortizedRecipt> data) const{
    return data->length > 0 && !data->vendor.isEmpty() && !data->items.isEmpty();
}
