#pragma once

#include "yearwidget.h"
#include <QWidget>
#include <QStandardItemModel>
#include <QFile>
#include <QButtonGroup>
#include <QDate>

namespace Ui {
class CategoryPane;
}

class CategoryPane : public QWidget
{
    Q_OBJECT

public:
    explicit CategoryPane(QWidget *parent = nullptr);
    ~CategoryPane();
    void save();

signals:
    void initialized();

protected:
    void init();
    virtual void setupData();
    virtual void setupBehaviour();
    virtual QString dataFileName() = 0;
    virtual QString monthDataFileName() = 0;
    virtual QVariant loadMonthData(const int year, const int month) = 0;
    bool hasYear(const int year);
    YearWidget* addYear(const int year);
    YearWidget* getYearItem(const int year) const;
    MonthWidget* addMonth(const int year, const int month);
    bool hasData(int year, int month);
    QFile* getData(int year, int month);
    QPushButton* getAddButton() const;
    virtual void loadData(const QDate date) = 0;

    QList<YearWidget*> years;
    QDate loadedDate;

protected slots:
    virtual void deleteDay(DayWidget* dayWidget);
//     virtual void updateItem();

private slots:
    void displayData(DataHolder* item);
    void loadOlderData();
    void finishEdit();
    void cancelEdit();

private:
    Ui::CategoryPane *ui;
    QString baseDir = "D:\\budgeting\\data";
    QButtonGroup* buttonGroup;
    void setTitle(const QString &newTitle);
};
