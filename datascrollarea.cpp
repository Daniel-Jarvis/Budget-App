#include "datascrollarea.h"
#include <QScrollBar>
#include <QWheelEvent>

DataScrollArea::DataScrollArea(QWidget* parent) : QScrollArea(parent){
    scrollTimer.setSingleShot(true);
    scrollTimer.setInterval(150);
    connect(&scrollTimer, &QTimer::timeout, this, [this]{scrolling = false;});
}

void DataScrollArea::setLoading(const bool loading){
    this->loading = loading;
}

void DataScrollArea::wheelEvent(QWheelEvent *event){
    scrollTimer.start();

    if(!scrolling){
        scrolling = true;
        QScrollBar* bar = verticalScrollBar();
        bool atTop = bar->value() == bar->minimum();
        bool scrollingUp = event->angleDelta().y() > 0;
        if(atTop && scrollingUp && !loading){
            loading = true;
            emit requestData();
        }
    }

    QScrollArea::wheelEvent(event);
}
