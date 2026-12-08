#ifndef MONTHLYDISTRIBUTIONPIECHART_H
#define MONTHLYDISTRIBUTIONPIECHART_H

#include "../expense/expensecategory.h"
#include <QWidget>
#include <QtCharts/QChart>
#include <QLabel>

namespace Ui {
class MonthlyDistributionPieChart;
}

class MonthlyDistributionPieChart : public QWidget
{
    Q_OBJECT

public:
    explicit MonthlyDistributionPieChart(QWidget *parent = nullptr);
    ~MonthlyDistributionPieChart();

private slots:
    void updateChart();
    void updateYearSelect();
    void onSLiceHovered(bool state);

private:
    bool eventFilter(QObject* obj, QEvent* event);
    Ui::MonthlyDistributionPieChart *ui;
    QChart* chart;
    QLabel* toolTipLabel;
    QMap<ExpenseCategory, float> data;
    QList<int> years;
    void setupUiData();
};

#endif // MONTHLYDISTRIBUTIONPIECHART_H
