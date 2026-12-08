#include "yearwidget.h"
#include "ui_yearwidget.h"

YearWidget::YearWidget(int year, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::YearWidget), year(year)
{
    ui->setupUi(this);
    ui->yearLabel->setText(QString::number(year));
}

YearWidget::~YearWidget()
{
    delete ui;
}

bool YearWidget::hasMonth(const int month) const{
    for(auto it = children.begin(); it != children.end(); it++){
        if((*it)->getMonth() == month)
            return true;
    }
    return false;
}

MonthWidget* YearWidget::addMonth(const int month){
    qInfo() << "Adding month " << month;

    MonthWidget* newMonth = new MonthWidget(month, this);
    connect(newMonth, &MonthWidget::dataClicked, this, [this](DataHolder* dataHolder){
        emit dataClicked(dataHolder);
    });
    connect(newMonth, &MonthWidget::dayDeleted, this, &YearWidget::dayDeleted);

    if(buttonGroup)
        newMonth->setButtonGroup(buttonGroup);

    int idx = 0;
    while(idx < children.size() && *children[idx] < *newMonth){
        idx++;
    }
    children.insert(idx, newMonth);

    this->setUpdatesEnabled(false);

    while(QLayoutItem* child = ui->monthsLayout->takeAt(0)){
        delete child;
    }

    for(auto it = children.begin(); it != children.end(); it++){
        ui->monthsLayout->addWidget(*it);
    }

    this->setUpdatesEnabled(true);

    return newMonth;
}

MonthWidget *YearWidget::getMonth(const int month) const{
    for(auto it = children.begin(); it != children.end(); it++){
        if((*it)->getMonth() == month)
            return  *it;
    }
    return nullptr;
}

int YearWidget::getYear() const{
    return year;
}

void YearWidget::setButtonGroup(QButtonGroup *buttonGroup){
    this->buttonGroup = buttonGroup;
    for(auto it = children.begin(); it != children.end(); it++){
        (*it)->setButtonGroup(this->buttonGroup);
    }
}

bool YearWidget::operator<(const YearWidget &other) const{
    return this->year < other.year;
}

const QList<MonthWidget *> &YearWidget::getChildren() const{
    return children;
}

void YearWidget::deleteDay(DayWidget *dayWidget){
    emit dayDeleted(dayWidget);
}
