#ifndef YEARWIDGET_H
#define YEARWIDGET_H

#include "monthwidget.h"
#include "dataholder.h"
#include <QWidget>
#include <QButtonGroup>

namespace Ui {
class YearWidget;
}

class YearWidget : public QWidget
{
    Q_OBJECT

public:
    explicit YearWidget(int year, QWidget *parent = nullptr);
    ~YearWidget();
    bool hasMonth(const int month) const;
    MonthWidget* addMonth(const int month);
    MonthWidget* getMonth(const int month) const;
    int getYear() const;
    void setButtonGroup(QButtonGroup* buttonGroup);
    bool operator<(const YearWidget& other) const;
    const QList<MonthWidget*>& getChildren() const;

signals:
    void dataClicked(DataHolder* dataHolder);
    void dayDeleted(DayWidget* dayWidget);

private slots:
    void deleteDay(DayWidget* dayWidget);

private:
    Ui::YearWidget *ui;
    int year;
    QList<MonthWidget*> children;
    QButtonGroup* buttonGroup;
};

#endif // YEARWIDGET_H
