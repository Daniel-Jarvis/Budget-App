#ifndef AMORTIZEDRECIPTSDISPLAYDIALOG_H
#define AMORTIZEDRECIPTSDISPLAYDIALOG_H

#include "../recipt.h"
#include <QDialog>
#include <QSharedPointer>

namespace Ui {
class AmortizedReciptsDisplayDialog;
}

class AmortizedReciptsDisplayDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AmortizedReciptsDisplayDialog(QWidget *parent = nullptr);
    ~AmortizedReciptsDisplayDialog();
    QList<QSharedPointer<AmortizedRecipt>> getNewRecipts() const;

private slots:
    void closeDialog();
    void createRecipt();
    void toggleHistoricRecipts();
    void showRecipt();

private:
    Ui::AmortizedReciptsDisplayDialog *ui;
    QList<QSharedPointer<AmortizedRecipt>> activeRecipts;
    QList<QSharedPointer<AmortizedRecipt>> newRecipts;
    QList<QSharedPointer<AmortizedRecipt>> historicRecipts;
    bool showingHistoric;
    bool validateRecipt(const QSharedPointer<AmortizedRecipt> data) const;
    int displayDialog(QSharedPointer<AmortizedRecipt> data, bool editable);
    void addRecipt(QSharedPointer<AmortizedRecipt> data);
    void addHistoricRecipt(QSharedPointer<AmortizedRecipt> data);
};

#endif // AMORTIZEDRECIPTSDISPLAYDIALOG_H
