#ifndef DAYWIDGET_H
#define DAYWIDGET_H

#include "dataholder.h"
#include <QPushButton>
#include <QMenu>

namespace Ui {
class DayWidget;
}

class DayWidget : public QPushButton, public DataHolder
{
    Q_OBJECT

public:
    explicit DayWidget(const QString& text, QWidget *parent = nullptr);
    QVariant getData() const override;
    void setData(const QVariant& data);
    bool operator<(const DayWidget& other) const;

signals:
    void requestDelete();

protected:
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    Ui::DayWidget *ui;
    QVariant data;
    QMenu* contextMenu;

private slots:
    void showContextMenu(const QPoint &pos);
};

#endif // DAYWIDGET_H
