#include "monthlyexpenditurechart.h"
#include "ui_monthlyexpenditurechart.h"
#include "visdownloader.h"
#include "../datamanagement/datamanagement.h"
#include "../expense/expensecategorymanager.h"
#include <QtCharts/QLegendMarker>

MonthlyExpenditureChart::MonthlyExpenditureChart(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MonthlyExpenditureChart)
    , chart(new QChart)
{
    ui->setupUi(this);

    setupChart();
    QSet<ExpenseCategory> categories = ExpenseCategoryManager::getCategories();
    for(const ExpenseCategory& category : categories){
        disabledSeriesMap[category.name] = false;
    }
    disabledSeriesMap["Total"] = false;

    QList<int> years = DataManagement::getAvailableYears();
    std::sort(years.begin(), years.end(), std::greater<int>());
    for(const int& year : years){
        ui->yearSelectionBox->addItem(QString::number(year), year);
    }

    connect(ui->yearSelectionBox, &QComboBox::currentIndexChanged, this, &MonthlyExpenditureChart::updateChart);
    connect(ui->downloadButton, &QPushButton::clicked, this, [this](){
        saveChart(ui->chartWidget);
    });

    ui->yearSelectionBox->setCurrentIndex(0);
    updateChart();
}

MonthlyExpenditureChart::~MonthlyExpenditureChart(){
    delete ui;
}

void MonthlyExpenditureChart::updateChart(){
    int year = ui->yearSelectionBox->currentData().toInt();
    chart->removeAllSeries();
    if(!xAxis){
        chart->removeAxis(xAxis);
        delete xAxis;
    }
    if(!yAxis){
        chart->removeAxis(yAxis);
        delete yAxis;
    }

    xAxis = new QCategoryAxis;
    QStringList months = {"Jan","Feb","Mar","Apr","May","Jun", "Jul","Aug","Sep","Oct","Nov","Dec"};
    for(int i=0; i<months.size(); i++){
        xAxis->append(months[i], i+1);
    }
    xAxis->setRange(1, 12);

    yAxis = new QValueAxis;
    yAxis->setTitleText("Amount");

    chart->addAxis(xAxis, Qt::AlignBottom);
    chart->addAxis(yAxis, Qt::AlignLeft);

    QList<QString> dataMonths = DataManagement::getAvailableMonthsInYear(year);
    QSet<ExpenseCategory> categories = ExpenseCategoryManager::getCategories();
    QLocale locale;
    for(int i=1; i<13; i++){
        QString monthName = locale.monthName(i);
        if(!dataMonths.contains(monthName)){
            for(const ExpenseCategory& category : categories){
                data[category.name].append(qQNaN());
            }
            data["Total"].append(qQNaN());
        } else {
            auto dataFromMonth = DataManagement::getExpenseData(year, monthName);
            for(const ExpenseCategory& category : categories){
                data[category.name].append(dataFromMonth[category]);
            }
            float total = 0;
            for(const float& value : dataFromMonth)
                total += value;
            data["Total"].append(total);
        }
    }
    yAxis->setRange(0, getMaxDataValue());

    for(auto it = data.begin(); it != data.end(); it++){
        QString key = it.key();
        QList<qreal> value = it.value();
        QLineSeries* series = new QLineSeries;
        for(int i=0; i<12; i++){
            series->append(i+1, value[i]);
        }
        series->setName(key);
        chart->addSeries(series);
        series->attachAxis(xAxis);
        series->attachAxis(yAxis);
    }

    for(QLegendMarker* marker : chart->legend()->markers()){
        connect(marker, &QLegendMarker::clicked, this, [this, marker](){
            QAbstractSeries* series = marker->series();
            bool disabled = series->property("disabled").toBool();
            disabled = !disabled;
            series->setProperty("disabled", disabled);
            series->setOpacity(disabled ? 0 : 1.0);
            yAxis->setRange(0, getMaxDataValue());
            chart->update();
        });
    }
}


void MonthlyExpenditureChart::setupChart(){
    chart->setTitle("Expenditure Across Months");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->setAnimationOptions(QChart::AllAnimations);

    ui->chartWidget->setChart(chart);
    ui->chartWidget->setRenderHint(QPainter::Antialiasing);
}

qreal MonthlyExpenditureChart::getMaxDataValue(){
    qreal max = 0;
    for(auto it = data.begin(); it != data.end(); it++){
        QString name = it.key();
        if(disabledSeriesMap[name])
            continue;
        QList<qreal> values = it.value();
        for(qreal value : values){
            if(value > max)
                max = value;
        }
    }
    return max;
}
