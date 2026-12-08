#include "monthlydistributionpiechart.h"
#include "ui_monthlydistributionpiechart.h"
#include "visdownloader.h"
#include "../datamanagement/datamanagement.h"
#include "../expense/expensecategorymanager.h"
#include <QDir>
#include <QtCharts/QPieSeries>
#include <QToolTip>
#include <QMainWindow>

MonthlyDistributionPieChart::MonthlyDistributionPieChart(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MonthlyDistributionPieChart)
    , chart(new QChart)
{
    ui->setupUi(this);

    toolTipLabel = new QLabel;
    toolTipLabel->setWindowFlag(Qt::ToolTip);
    toolTipLabel->setAttribute(Qt::WA_ShowWithoutActivating);
    toolTipLabel->setStyleSheet(
            "QLabel {"
            " background-color: #353535;"
            " color: white;"
            " border: 1px solid #555;"
            " padding: 4px;"
            "}"
        );
    toolTipLabel->hide();

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignRight);
    chart->setAnimationOptions(QChart::AllAnimations);

    ui->chartView->setChart(chart);
    ui->chartView->setMouseTracking(true);
    ui->chartView->viewport()->installEventFilter(this);

    years = DataManagement::getAvailableYears();
    setupUiData();

    connect(ui->yearSelectionBox, &QComboBox::currentIndexChanged, this, &MonthlyDistributionPieChart::updateYearSelect);
    connect(ui->monthSelectionBox, &QComboBox::currentIndexChanged, this, &MonthlyDistributionPieChart::updateChart);
    connect(ui->downloadButton, &QPushButton::clicked, this, [this](){
        saveChart(ui->chartView);
    });

    updateYearSelect();
}

MonthlyDistributionPieChart::~MonthlyDistributionPieChart()
{
    delete ui;
    delete toolTipLabel;
}

void MonthlyDistributionPieChart::updateChart(){
    chart->removeAllSeries();

    int year = ui->yearSelectionBox->currentData().toInt();
    int month = ui->monthSelectionBox->currentData().toInt();
    QLocale locale;

    QPieSeries* pie = new QPieSeries(this);
    data = DataManagement::getExpenseData(year, ui->monthSelectionBox->currentText());
    for(const ExpenseCategory& category : data.keys()){
        QPieSlice* slice = pie->append(category.name, data[category]);
        connect(slice, &QPieSlice::hovered, this, &MonthlyDistributionPieChart::onSLiceHovered);
    }

    chart->addSeries(pie);
    chart->setTitle(QString("%1: %2 Expense Distibution").arg(year).arg(locale.monthName(month)));
}

void MonthlyDistributionPieChart::updateYearSelect(){

    int year = ui->yearSelectionBox->currentData().toInt();
    QList<QString> months = DataManagement::getAvailableMonthsInYear(year);

    for(const QString& month : std::as_const(months)){
        QDate date = QDate::fromString(month, "MMMM");
        ui->monthSelectionBox->addItem(month, date.month());
    }

    ui->monthSelectionBox->model()->sort(0);
    ui->monthSelectionBox->setCurrentIndex(ui->monthSelectionBox->count()-1);
    updateChart();
}

void MonthlyDistributionPieChart::onSLiceHovered(bool state){
    QPieSlice* slice = qobject_cast<QPieSlice*>(sender());
    if(!slice)
        return;

    if(state){
        float amount = slice->value();
        QString name = slice->label();
        double percent = slice->percentage() * 100;

        QString text = name + ": %" + QString::number(percent, 'f', 2) + " (" + QString::number(amount, 'f', 2) + ")";
        toolTipLabel->setText(text);
        toolTipLabel->adjustSize();
        toolTipLabel->move(QCursor::pos() + QPoint(12, 12));
        toolTipLabel->show();
        slice->setExploded(true);

    } else {
        toolTipLabel->hide();
        slice->setExploded(false);
    }
}

bool MonthlyDistributionPieChart::eventFilter(QObject *obj, QEvent *event){
    qDebug() << "filtering";
    if(obj == ui->chartView && toolTipLabel->isVisible() ){
        qDebug() << "filtering stage 2";
        if(event->type() == QEvent::MouseMove){
            qDebug() << "filtering stage 3";
            toolTipLabel->move(QCursor::pos() + QPoint(12, 12));
            return true;
        }
    }

    return QObject::eventFilter(obj, event);
}

void MonthlyDistributionPieChart::setupUiData(){
    int maxYear = 0;
    for (const int& year : std::as_const(years)){
        ui->yearSelectionBox->addItem(QString::number(year), year);
        if(maxYear < year)
            maxYear = year;
    }
}
