#pragma once
#include <QMainWindow>
#include <QSharedPointer>
#include "visualization/monthlyexpenditurechart.h"
#include "visualization/monthlydistributionpiechart.h"
#include "expense/recipt.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void showExpenseCategoryDialog();
    void showAmortizedReciptsDialog();
    void showRecurringReciptsDialog();
    void backup();

private:
    Ui::MainWindow *ui;
    MonthlyExpenditureChart* chart = nullptr;
    MonthlyDistributionPieChart* pie = nullptr;
    void updateAmortizedRecipts(QList<QSharedPointer<AmortizedRecipt>> recipts);
    void updateRecurringRecipts(QList<QSharedPointer<RecurringRecipt>> recipts);
    void save();
};
