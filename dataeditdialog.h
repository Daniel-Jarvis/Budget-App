#ifndef DATAEDITDIALOG_H
#define DATAEDITDIALOG_H

#include "saveabledata.h"
#include <QDialog>

namespace Ui {
class DataEditDialog;
}

class DataEditDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DataEditDialog(QSharedPointer<SaveableData> data, QWidget *parent = nullptr);
    ~DataEditDialog();
    void setEditable(bool editable);

private slots:
    void updateData();

private:
    Ui::DataEditDialog *ui;
};

#endif // DATAEDITDIALOG_H
