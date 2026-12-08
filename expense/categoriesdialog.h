#ifndef CATEGORIESDIALOG_H
#define CATEGORIESDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QVBoxLayout>

namespace Ui {
class CategoriesDialog;
}

class CategoriesDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CategoriesDialog(QWidget *parent = nullptr);
    ~CategoriesDialog();

private slots:
    void addNewCategoryEdit();
    void onAccept();
    void onReject();

private:
    QList<QLineEdit*> categories;
    Ui::CategoriesDialog *ui;
    QVBoxLayout* categoryLayout;
};

#endif // CATEGORIESDIALOG_H
