#include "expandingsidebar.h"
#include "ui_expandingsidebar.h"
#include <QButtonGroup>

ExpandingSidebar::ExpandingSidebar(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ExpandingSidebar){
    ui->setupUi(this);
    setFixedWidth(collapsedWidth);
    QButtonGroup* group = new QButtonGroup(this);
    group->setExclusive(true);
    group->addButton(ui->incomeButton);
    group->addButton(ui->expensesButton);
    group->addButton(ui->homeButton);

    animation = new QPropertyAnimation(this, "minimumWidth");
    animation->setDuration(animationLength);

    connect(ui->homeButton, &QToolButton::clicked, this, [=]{emit pageSelected(0); });
    connect(ui->expensesButton, &QToolButton::clicked, this, [=]{emit pageSelected(1); });
    connect(ui->incomeButton, &QToolButton::clicked, this, [=]{emit pageSelected(2); });
}

ExpandingSidebar::~ExpandingSidebar(){
    delete ui;
}

void ExpandingSidebar::enterEvent(QEnterEvent *event){
    expand();
}

void ExpandingSidebar::leaveEvent(QEvent *event){
    collapse();
}

void ExpandingSidebar::expand(){
    animation->stop();
    animation->setStartValue(width());
    animation->setEndValue(expandedWidth);
    animation->start();

    ui->homeButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    ui->expensesButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    ui->incomeButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
}

void ExpandingSidebar::collapse(){
    animation->stop();
    animation->setStartValue(width());
    animation->setEndValue(collapsedWidth);
    animation->start();

    ui->homeButton->setToolButtonStyle(Qt::ToolButtonIconOnly);
    ui->expensesButton->setToolButtonStyle(Qt::ToolButtonIconOnly);
    ui->incomeButton->setToolButtonStyle(Qt::ToolButtonIconOnly);
}
