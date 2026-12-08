#ifndef DATASCROLLAREA_H
#define DATASCROLLAREA_H

#include <QScrollArea>
#include <QTimer>

class DataScrollArea : public QScrollArea
{
    Q_OBJECT
public:
    DataScrollArea(QWidget* parent = nullptr);
    void setLoading(const bool loading);

protected:
    void wheelEvent(QWheelEvent* event) override;

signals:
    void requestData();

private:
    bool loading;
    bool scrolling;
    QTimer scrollTimer;
};

#endif // DATASCROLLAREA_H
