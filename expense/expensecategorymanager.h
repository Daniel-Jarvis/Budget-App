#ifndef EXPENSECATEGORYMANAGER_H
#define EXPENSECATEGORYMANAGER_H

#include "expensecategory.h"
#include <QSet>
#include <QString>

class ExpenseCategoryManager
{
public:
    ~ExpenseCategoryManager();
    static void addCategory(const QString& newCategory);
    static bool hasCategory(const QString& category);
    static const QSet<ExpenseCategory>& getCategories();
    static ExpenseCategory getCategory(const QString& name);
    static void updateCategories(const QList<ExpenseCategory>& newCategories);
    static void setCategoryInUse(const QString& category);
    void save();

private:
    QSet<ExpenseCategory> categories;
    ExpenseCategoryManager();
    static ExpenseCategoryManager& get();
    void addCategoryImpl(const QString& newCategory);
    bool hasCategoryImpl(const QString& category) const;
    const QSet<ExpenseCategory>& getCategoriesImpl() const;
    ExpenseCategory getCategoryImpl(const QString& name) const;
    void updateCategoriesImpl(const QList<ExpenseCategory>& newCategories);
    void setCategoryInUseImpl(const QString& category);
    // void saveImpl() const;
    void load();
};

#endif // EXPENSECATEGORYMANAGER_H
