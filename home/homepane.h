#ifndef HOMEPANE_H
#define HOMEPANE_H

#include <QWidget>

namespace Ui {
class HomePane;
}

class HomePane : public QWidget
{
    Q_OBJECT

public:
    explicit HomePane(QWidget *parent = nullptr);
    ~HomePane();
    void setBackupEnabled(bool enabled);

signals:
    void backup();

private slots:
    void updateBaseDir();
    void updateBackupDir();

private:
    Ui::HomePane *ui;
};

#endif // HOMEPANE_H
