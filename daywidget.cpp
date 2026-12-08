#include "daywidget.h"
#include <QMouseEvent>

DayWidget::DayWidget(const QString &text, QWidget *parent)
    : QPushButton(parent){
    setText(text);
    setCheckable(true);
    setContextMenuPolicy(Qt::CustomContextMenu);
    contextMenu = new QMenu(this);
    contextMenu->addAction("delete");
    connect(this, &QWidget::customContextMenuRequested, this, &DayWidget::showContextMenu);
}

QVariant DayWidget::getData() const{
    return data;
}

void DayWidget::setData(const QVariant &data){
    this->data = data;
}

bool DayWidget::operator<(const DayWidget &other) const{
    return text() < other.text();
}

void DayWidget::mouseReleaseEvent(QMouseEvent *event){
    if(event->button() == Qt::LeftButton
        || event->button() == Qt::RightButton){
        setChecked(true);
    }
    QPushButton::mouseReleaseEvent(event);
}

void DayWidget::showContextMenu(const QPoint &pos){
    QAction* selectedAction = contextMenu->exec(mapToGlobal(pos));
    if(selectedAction)
        emit requestDelete();
}
