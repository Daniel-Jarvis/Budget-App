#ifndef RECURRINGRECIPTSDISPLAYDIALOG_H
#define RECURRINGRECIPTSDISPLAYDIALOG_H

#include "../recipt.h"
#include <QDialog>

namespace Ui {
class RecurringReciptsDisplayDialog;
}

class RecurringReciptsDisplayDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RecurringReciptsDisplayDialog(QWidget *parent = nullptr);
    ~RecurringReciptsDisplayDialog();
    QList<QSharedPointer<RecurringRecipt>> getNewRecipts();
    // void updateSavedData() override; TODO, this entire class needs to be updated to

private slots:
    void closeDialog();
    void createRecipt();
    void showRecipt();

private:
    Ui::RecurringReciptsDisplayDialog *ui;
    QList<QSharedPointer<RecurringRecipt>> newRecipts;
    bool validateRecipt(QSharedPointer<RecurringRecipt> recipt) const;
    int displayDialog(QSharedPointer<RecurringRecipt> data);
    void addRecipt(QSharedPointer<RecurringRecipt> data);
};

#endif // RECURRINGRECIPTSDISPLAYDIALOG_H
