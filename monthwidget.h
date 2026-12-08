#ifndef MONTHWIDGET_H
#define MONTHWIDGET_H

#include "daywidget.h"
#include "dataholder.h"
#include <QWidget>
#include <QVariant>
#include <QButtonGroup>

namespace Ui {
class MonthWidget;
}

class MonthWidget : public QWidget, public DataHolder
{
    Q_OBJECT

public:
    explicit MonthWidget(int month, QWidget *parent = nullptr);
    ~MonthWidget();
    DayWidget* addChild(const QString& title, const QVariant& data);
    void removeChild(DayWidget* child);
    const QList<DayWidget*>& getChildren() const;
    void setData(const QVariant& data);
    QVariant getData() const override;
    virtual bool hasAdditionalData() const override;
    virtual QList<QVariant> getAdditionalData() const override;
    const int getMonth() const;
    void setButtonGroup(QButtonGroup* buttonGroup);
    bool operator<(const MonthWidget& other) const;

signals:
    void dataClicked(DataHolder* dataHolder);
    void dayDeleted(DayWidget* dayWidget);

private:
    Ui::MonthWidget *ui;
    int month;
    QVariant data;
    QList<DayWidget*> children;
    QButtonGroup* buttonGroup;
};

#endif // MONTHWIDGET_H
