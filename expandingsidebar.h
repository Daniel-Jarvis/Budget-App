#ifndef EXPANDINGSIDEBAR_H
#define EXPANDINGSIDEBAR_H

#include <QWidget>
#include <QPropertyAnimation>

namespace Ui {
class ExpandingSidebar;
}

class ExpandingSidebar : public QWidget
{
    Q_OBJECT

public:
    explicit ExpandingSidebar(QWidget *parent = nullptr);
    ~ExpandingSidebar();

signals:
    void pageSelected(int index);

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    Ui::ExpandingSidebar *ui;
    QPropertyAnimation* animation;
    const int collapsedWidth = 70;
    const int expandedWidth = 120;
    const int animationLength = 100;
    void expand();
    void collapse();
};

#endif // EXPANDINGSIDEBAR_H
