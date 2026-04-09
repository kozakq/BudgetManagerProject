#ifndef BUDGETMANAGER_H
#define BUDGETMANAGER_H

#include <QMainWindow>
#include "datastore.h"
#include "transactionmodel.h"
#include "chartmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class BudgetManager; }
QT_END_NAMESPACE

class BudgetManager : public QMainWindow
{
    Q_OBJECT

public:
    explicit BudgetManager(QWidget *parent = nullptr);
    QString chooseCategory(const QString& current = "");
    ~BudgetManager();

private slots:
    void onSetBudget();
    void onAddExpense();
    void onEditExpense();
    void onDeleteExpense();
    void loadData();
    void saveData() const;


private:
    Ui::BudgetManager *ui;

    DataStore store;
    TransactionModel* model;
    ChartManager* chart;

    double monthlyBudget = 0.0;

    double totalSpent() const;
    void refreshUI();

};

#endif // BUDGETMANAGER_H
