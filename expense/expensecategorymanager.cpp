#include "expensecategorymanager.h"
#include "expensecategorywrapper.h"
#include "../datamanagement/sqldatamanagement.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QMetaEnum>

ExpenseCategoryManager::~ExpenseCategoryManager(){
    // save();
    categories.clear();
}

void ExpenseCategoryManager::addCategory(const QString& newCategory){
    get().addCategoryImpl(newCategory);
}

bool ExpenseCategoryManager::hasCategory(const QString &category){
    return get().hasCategoryImpl(category);
}

const QSet<ExpenseCategory>& ExpenseCategoryManager::getCategories(){
    return get().getCategoriesImpl();
}

ExpenseCategory ExpenseCategoryManager::getCategory(const QString &name){
    return get().getCategoryImpl(name);
}

void ExpenseCategoryManager::updateCategories(const QList<ExpenseCategory> &newCategories){
    return get().updateCategoriesImpl(newCategories);
}

void ExpenseCategoryManager::setCategoryInUse(const QString &category){
    get().setCategoryInUseImpl(category);
}

void ExpenseCategoryManager::save(){
    //Kinda scary
    SqlDataManagement::clearExpenseCategories();
    SqlDataManagement::saveExpenseCategories(categories);
}

ExpenseCategoryManager::ExpenseCategoryManager() {
    load();
}

ExpenseCategoryManager &ExpenseCategoryManager::get(){
    static ExpenseCategoryManager instance;
    return instance;
}

void ExpenseCategoryManager::addCategoryImpl(const QString& newCategory){
    if(hasCategoryImpl(newCategory))
        return;

    ExpenseCategory category;
    category.name = newCategory;
    category.inUse = false;
    categories.insert(category);
}

bool ExpenseCategoryManager::hasCategoryImpl(const QString& category) const{
    ExpenseCategory testCategory{category, false};
    for(const ExpenseCategory& expense : categories){
        if(testCategory == expense)
            return true;
    }
    return false;
}

const QSet<ExpenseCategory>& ExpenseCategoryManager::getCategoriesImpl() const{
    return categories;
}

ExpenseCategory ExpenseCategoryManager::getCategoryImpl(const QString &name) const{
    QString trueName;
    if(name.length() == 1){
        ExpenseCategoryWrapper::ExpenseCategory tmp = static_cast<ExpenseCategoryWrapper::ExpenseCategory>(name.toInt());
        QMetaEnum metaEnum = QMetaEnum::fromType<ExpenseCategoryWrapper::ExpenseCategory>();
        trueName = metaEnum.valueToKey(tmp);
    } else {
        trueName = name;
    }

    ExpenseCategory testCategory{trueName, false};
    for(const ExpenseCategory& category : categories){
        if(testCategory == category)
            return category;
    }
    return ExpenseCategory{"Null", false};
}

void ExpenseCategoryManager::updateCategoriesImpl(const QList<ExpenseCategory> &newCategories){
    categories.clear();
    for(const ExpenseCategory& newCategory : newCategories)
        categories.insert(newCategory);
    save();
}

void ExpenseCategoryManager::setCategoryInUseImpl(const QString &category){
    ExpenseCategory tmp = getCategoryImpl(category);
    if(tmp.inUse || tmp.name == "Null")
        return;

    categories.remove(tmp);
    tmp.inUse = true;
    categories.insert(tmp);
}

void ExpenseCategoryManager::load(){
    auto categoryNames = SqlDataManagement::getExpenseCategories();
    for(auto it = categoryNames.cbegin(); it != categoryNames.cend(); it++){
        categories.insert({*it, true});
    }
}
