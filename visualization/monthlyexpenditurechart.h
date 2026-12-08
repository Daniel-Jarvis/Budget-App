#ifndef MONTHLYEXPENDITURECHART_H
#define MONTHLYEXPENDITURECHART_H

#include "../expense/expensecategory.h"
#include <QWidget>
#include <QMap>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QCategoryAxis>

namespace Ui {
class MonthlyExpenditureChart;
}

class MonthlyExpenditureChart : public QWidget
{
    Q_OBJECT

public:
    explicit MonthlyExpenditureChart(QWidget *parent = nullptr);
    ~MonthlyExpenditureChart();

private slots:
    void updateChart();

private:
    Ui::MonthlyExpenditureChart *ui;
    QChart* chart;
    QValueAxis *yAxis;
    QCategoryAxis *xAxis;
    QMap<QString, QList<qreal>> data;
    QMap<QString, bool> disabledSeriesMap;
    void setupChart();
    qreal getMaxDataValue();
};

#endif // MONTHLYEXPENDITURECHART_H
