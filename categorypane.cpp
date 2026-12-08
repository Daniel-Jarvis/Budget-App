#include "categorypane.h"
#include "ui_categorypane.h"
#include "datamanagement/datamanagement.h"
#include <QTimer>
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QSplitter>
#include <QScrollBar>

CategoryPane::CategoryPane(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CategoryPane)
{
    ui->setupUi(this);
    QSplitter* splitter = new QSplitter(this);
    splitter->addWidget(ui->contentContainer);
    splitter->addWidget(ui->dataDisplayScroll);
    ui->mainLayout->addWidget(splitter);
    QTimer::singleShot(0, this, &CategoryPane::init);
    buttonGroup = new QButtonGroup(this);
    buttonGroup->setExclusive(true);
    ui->dataDisplayWidgetHolder->setEditable(true);
    ui->dataDisplayScroll->hide();

    connect(ui->contentScroll, &DataScrollArea::requestData, this, &CategoryPane::loadOlderData);
    connect(ui->finishEditButton, &QPushButton::clicked, this, &CategoryPane::finishEdit);
    connect(ui->cancelEditButton, &QPushButton::clicked, this, &CategoryPane::cancelEdit);
}

void CategoryPane::init(){
    setupBehaviour();
    setupData();
    emit initialized();
}

CategoryPane::~CategoryPane()
{
    delete ui;
}

void CategoryPane::setupData(){

}

void CategoryPane::setupBehaviour(){

}

bool CategoryPane::hasYear(const int year){
    for(auto it = years.begin(); it != years.end(); it++){
        if((*it)->getYear() == year)
            return true;
    }
    return false;
}

YearWidget* CategoryPane::addYear(const int year){
    if(hasYear(year))
        return nullptr;

    YearWidget* newYear = new YearWidget(year, this);
    connect(newYear, &YearWidget::dataClicked, this, &CategoryPane::displayData);
    connect(newYear, &YearWidget::dayDeleted, this, &CategoryPane::deleteDay);

    newYear->setButtonGroup(buttonGroup);

    int idx = 0;
    while(idx < years.size() && *years[idx] < *newYear){
        idx++;
    }
    years.insert(idx, newYear);

    this->setUpdatesEnabled(false);

    while(QLayoutItem* child = ui->contentDisplayArea->layout()->takeAt(0)){
        delete child;
    }

    for(auto it = years.begin(); it != years.end(); it++){
        ui->contentDisplayArea->layout()->addWidget(*it);
    }
    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(ui->contentDisplayArea->layout());
    layout->addStretch(1);

    this->setUpdatesEnabled(true);

    return newYear;
}

YearWidget *CategoryPane::getYearItem(const int year) const{
    YearWidget* foundWidget = nullptr;
    for(auto it = years.begin(); it != years.end(); it++){
        if((*it)->getYear() == year){
            foundWidget = *it;
            break;
        }
    }

    return foundWidget;
}

MonthWidget* CategoryPane::addMonth(const int year, const int month){

    YearWidget* yearWidget;
    if(!hasYear(year))
        yearWidget = addYear(year);
    else
        yearWidget = getYearItem(year);

    MonthWidget* newMonth;
    if(!yearWidget->hasMonth(month))
        newMonth = yearWidget->addMonth(month);
    else
        newMonth = yearWidget->getMonth(month);

    QLocale locale;
    // QString filename = DataManagement::getBaseDir() + "\\" + QString::number(year) + "\\" + locale.monthName(month) + "\\" + monthDataFileName();
    QVariant data = loadMonthData(year, month);

    yearWidget->getMonth(month)->setData(data);

    return newMonth;
}

bool CategoryPane::hasData(int year, int month){
    QLocale locale;
    QFile file(DataManagement::getBaseDir() + "\\" + QString::number(year) + "\\" + locale.monthName(month) + "\\" + dataFileName());
    return file.exists();
}

QFile* CategoryPane::getData(int year, int month){
    QLocale locale;
    QFile* file = new QFile(DataManagement::getBaseDir() + "\\" + QString::number(year) + "\\" + locale.monthName(month) + "\\" + dataFileName());
    return file;
}

QPushButton *CategoryPane::getAddButton() const{
    return ui->addButton;
}

void CategoryPane::deleteDay(DayWidget *dayWidget) {
    ui->dataDisplayWidgetHolder->clear();
}

void CategoryPane::displayData(DataHolder *item){
    if(ui->dataDisplayScroll->isHidden())
        ui->dataDisplayScroll->show();
    else
        ui->dataDisplayWidgetHolder->updateData();

    QVariant variant = item->getData();
    if(!variant.isValid())
        return;

    QSharedPointer<SaveableData> data = variant.value<QSharedPointer<SaveableData>>();
    ui->dataDisplayWidgetHolder->setData(data);
    if(item->hasAdditionalData())
        ui->dataDisplayWidgetHolder->setAdditionalData(item->getAdditionalData());
}

void CategoryPane::loadOlderData(){
    //TODO: the preserving of position does not work
    QScrollBar* bar = ui->contentScroll->verticalScrollBar();
    int oldMax = bar->maximum();

    loadedDate = loadedDate.addMonths(-1);
    qInfo() << "Loading older data " << loadedDate;
    loadData(loadedDate);

    ui->contentScroll->widget()->layout()->activate();
    ui->contentScroll->widget()->adjustSize();

    int newMax = bar->maximum();
    bar->setValue(newMax - oldMax);

    ui->contentScroll->setLoading(false);
}

void CategoryPane::finishEdit(){
    ui->dataDisplayWidgetHolder->updateData();
    ui->dataDisplayScroll->hide();
}

void CategoryPane::cancelEdit(){
    ui->dataDisplayWidgetHolder->clear();
    ui->dataDisplayScroll->hide();
}


void CategoryPane::save(){
    //TODO: only save modified items
    for(auto yearIt = years.begin(); yearIt != years.end(); yearIt++){
        YearWidget* yearItem = *yearIt;
        for(auto monthIt = yearItem->getChildren().begin(); monthIt != yearItem->getChildren().end(); monthIt++){
            MonthWidget* monthItem = *monthIt;
            QVariant monthVariant = monthItem->getData();
            if(monthVariant.isValid()){
                QSharedPointer<SaveableData> monthData = monthVariant.value<QSharedPointer<SaveableData>>();
                DataManagement::saveData(QList<QSharedPointer<SaveableData>>{monthData}, yearItem->getYear(), monthItem->getMonth(), monthDataFileName());
            }

            QList<QSharedPointer<SaveableData>> dayData;
            dayData.reserve(monthItem->getChildren().size());
            for(auto it = monthItem->getChildren().begin(); it != monthItem->getChildren().end(); it++)
                dayData.append((*it)->getData().value<QSharedPointer<SaveableData>>());

            DataManagement::saveData(dayData, yearItem->getYear(), monthItem->getMonth(), dataFileName());
        }
    }
}
