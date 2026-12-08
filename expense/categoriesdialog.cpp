#include "categoriesdialog.h"
#include "ui_categoriesdialog.h"
#include "expensecategorymanager.h"
#include <QLineEdit>

CategoriesDialog::CategoriesDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::CategoriesDialog){
    ui->setupUi(this);
    setWindowTitle("Expense Categories");

    categoryLayout = new QVBoxLayout(ui->categoriesAreaContents);
    categoryLayout->setContentsMargins(10, 5, 10, 5);
    categoryLayout->setSpacing(5);
    ui->categoriesAreaContents->setLayout(categoryLayout);
    categories.reserve(ExpenseCategoryManager::getCategories().size());
    for(const ExpenseCategory& category : ExpenseCategoryManager::getCategories()){
        QLineEdit* categoryEdit = new QLineEdit(this);
        categoryEdit->setText(category.name);
        categoryEdit->setDisabled(category.inUse);
        categoryLayout->addWidget(categoryEdit);
        categories.append(categoryEdit);
    }
    categoryLayout->addStretch();

    connect(ui->addButton, &QPushButton::clicked, this, &CategoriesDialog::addNewCategoryEdit);
    connect(ui->updateButton, &QPushButton::clicked, this, &CategoriesDialog::onAccept);
    connect(ui->cancelButton, &QPushButton::clicked, this, &CategoriesDialog::onReject);
}

CategoriesDialog::~CategoriesDialog(){
    delete ui;
}

void CategoriesDialog::addNewCategoryEdit(){
    for(const QLineEdit* edit : categories){
        if(edit->text().isEmpty())
            return;
    }
    QLineEdit* newEdit = new QLineEdit(this);
    categoryLayout->insertWidget(categoryLayout->count()-1, newEdit);
    categories.append(newEdit);
}

void CategoriesDialog::onAccept(){
    QList<QString> categoryNames;
    QList<ExpenseCategory> updatedCategories;
    categoryNames.reserve(categories.size());
    updatedCategories.reserve(categories.size());
    for(const QLineEdit* edit : categories){
        if(!edit->text().isEmpty() && !categoryNames.contains(edit->text())){
            ExpenseCategory category;
            category.name = edit->text();
            category.inUse = !edit->isEnabled();

            categoryNames.append(edit->text());
            updatedCategories.append(category);
        }
    }
    ExpenseCategoryManager::updateCategories(updatedCategories);
    accept();
}

void CategoriesDialog::onReject(){
    reject();
}
