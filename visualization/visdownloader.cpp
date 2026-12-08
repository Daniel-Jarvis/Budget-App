#include "visdownloader.h"
#include <QPixmap>
#include <QFileDialog>

void saveChart(QChartView *chart){
    QString fileLoaction = QFileDialog::getSaveFileName(nullptr, "Save Graph To", "", "PNG Image (*.png);;JPEG Image (*.jpg)");
    if(fileLoaction.isEmpty())
        return;

    QPixmap pixmap = chart->grab();
    pixmap.save(fileLoaction);
}
