#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>

// using namespace QtCharts;


void testPlot(){
    QLineSeries* series = new QLineSeries();
    series->append(0,6);
    series->append(2,4);
    series->append(3,8);
    series->append(7,4);
    series->append(10,5);

    QChart* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Test");
    chart->createDefaultAxes();

    QChartView* chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    chartView->show();

}
