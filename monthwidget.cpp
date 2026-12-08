#include "monthwidget.h"
#include "ui_monthwidget.h"
#include "daywidget.h"
#include "saveabledata.h"

MonthWidget::MonthWidget(int month, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MonthWidget), month(month){
    ui->setupUi(this);
    QLocale locale;
    ui->monthButton->setText(locale.monthName(month));
    connect(ui->monthButton, &QPushButton::clicked, this, [this]{
        emit dataClicked(this);
    });
}

MonthWidget::~MonthWidget(){
    delete ui;
}

DayWidget* MonthWidget::addChild(const QString &title, const QVariant &data){
    DayWidget* newChild = new DayWidget(title, this);
    newChild->setData(data);
    connect(newChild, &QPushButton::clicked, this, [this, newChild]{
        emit dataClicked(newChild);
    });
    connect(newChild, &DayWidget::requestDelete, this, [this, newChild]{
        removeChild(newChild);
    });

    if(buttonGroup)
        buttonGroup->addButton(newChild);

    int idx = 0;
    while(idx < children.size() && *children[idx] < *newChild){
        idx++;
    }
    children.insert(idx, newChild);

    this->setUpdatesEnabled(false);

    while(QLayoutItem* child = ui->childrenLayout->takeAt(0)){
        delete child;
    }

    for(auto it = children.begin(); it != children.end(); it++){
        ui->childrenLayout->addWidget(*it);
    }

    this->setUpdatesEnabled(true);

    return newChild;
}

void MonthWidget::removeChild(DayWidget *child){

    int removeIdx;
    for(removeIdx=0; removeIdx<children.size(); removeIdx++){
        if(children[removeIdx]->text() == child->text())
            break;
    }
    children.remove(removeIdx);

    this->setUpdatesEnabled(false);

    while(QLayoutItem* layoutItem = ui->childrenLayout->takeAt(0)){
        delete layoutItem;
    }
    child->deleteLater();

    for(auto it = children.begin(); it != children.end(); it++){
        ui->childrenLayout->addWidget(*it);
    }

    this->setUpdatesEnabled(true);

    emit dayDeleted(child);
}

const QList<DayWidget *> &MonthWidget::getChildren() const{
    return children;
}

void MonthWidget::setData(const QVariant &data){
    this->data = data;
}

QVariant MonthWidget::getData() const{
    return data;
}

bool MonthWidget::hasAdditionalData() const{
    return data.value<QSharedPointer<SaveableData>>()->hasAdditionalData();
}

QList<QVariant> MonthWidget::getAdditionalData() const{
    QList<QVariant> additionalData;
    additionalData.reserve(children.size());
    for(auto it = children.begin(); it != children.end(); it++)
        additionalData.append((*it)->getData());
    return additionalData;
}

const int MonthWidget::getMonth() const{
    return month;
}

void MonthWidget::setButtonGroup(QButtonGroup *buttonGroup){
    this->buttonGroup = buttonGroup;
    this->buttonGroup->addButton(ui->monthButton);
    for(auto it = children.begin(); it != children.end(); it++){
        this->buttonGroup->addButton(*it);
    }
}

bool MonthWidget::operator<(const MonthWidget &other) const{
    return this->month < other.month;
}
