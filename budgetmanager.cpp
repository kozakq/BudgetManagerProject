#include "budgetmanager.h"
#include "ui_budgetmanager.h"

#include <QInputDialog>
#include <QMessageBox>
#include <QSettings>

// Constructor for UI and loads saved data
BudgetManager::BudgetManager(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::BudgetManager)
{
    ui->setupUi(this);

    model = new TransactionModel(ui->tableExpenses, &store, &monthlyBudget);
    chart = new ChartManager(ui->budgetPieChart);

    loadData();
    refreshUI();

    connect(ui->setBudgetButton, &QPushButton::clicked, this, &BudgetManager::onSetBudget);
    connect(ui->addExpenseButton, &QPushButton::clicked, this, &BudgetManager::onAddExpense);
    connect(ui->editExpenseButton, &QPushButton::clicked, this, &BudgetManager::onEditExpense);
    connect(ui->deleteExpenseButton, &QPushButton::clicked, this, &BudgetManager::onDeleteExpense);
}


// Destructor + saves data first
BudgetManager::~BudgetManager()
{
    saveData();
    delete ui;
    delete model;
    delete chart;
}

// Saves data so repetitive save state when reopened
void BudgetManager::saveData() const
{
    QSettings settings("MyCompany", "BudgetManager");

    settings.beginGroup("Budget");
    settings.setValue("monthlyBudget", monthlyBudget);
    settings.endGroup();

    settings.beginGroup("Transactions");
    settings.remove(""); // clear existing

    settings.setValue("count", store.items.size());

    for (int i = 0; i < store.items.size(); ++i)
    {
        const Transaction& t = store.items[i];
        settings.beginGroup(QString::number(i));
        settings.setValue("date", t.date);
        settings.setValue("amount", t.amount);
        settings.setValue("description", t.description);
        settings.setValue("category", t.category);
        settings.endGroup();
    }

    settings.endGroup();
}

// Loads the saved data
void BudgetManager::loadData()
{
    QSettings settings("MyCompany", "BudgetManager");

    settings.beginGroup("Budget");
    monthlyBudget = settings.value("monthlyBudget", 0.0).toDouble();
    settings.endGroup();

    settings.beginGroup("Transactions");
    int count = settings.value("count", 0).toInt();

    store.items.clear();

    for (int i = 0; i < count; ++i)
    {
        settings.beginGroup(QString::number(i));

        Transaction t;
        t.date = settings.value("date").toDate();
        t.amount = settings.value("amount").toDouble();
        t.description = settings.value("description").toString();
        t.category = settings.value("category").toString();

        store.items.append(t);
        settings.endGroup();
    }

    settings.endGroup();
}

// Categories option for expenses
QString BudgetManager::chooseCategory(const QString& current)
{
    QStringList categories = {
        "Rent",
        "Food",
        "Transportation",
        "Utilities",
        "Entertainment",
        "Investing",
        "Other"
    };

    bool ok;
    QString selected = QInputDialog::getItem(
        this,
        "Category",
        "Select category:",
        categories,
        qMax(0, categories.indexOf(current)),
        false,
        &ok
        );

    return ok ? selected : QString();
}



// Sets Budget
void BudgetManager::onSetBudget()
{
    bool ok;
    double value = ui->budgetInput->text().toDouble(&ok);
    if (!ok || value <= 0) {
        QMessageBox::warning(this, "Invalid", "Please enter a valid budget amount.");
        return;
    }

    monthlyBudget = value;
    refreshUI();
}


// Adds Expense Button Logic
void BudgetManager::onAddExpense()
{
    Transaction t;
    t.date = QDate::currentDate();

    bool ok;
    t.amount = QInputDialog::getDouble(this, "Amount", "Expense amount:", 0, 0, 100000, 2, &ok);
    if (!ok) return;

    t.description = QInputDialog::getText(this, "Description", "Enter description: (Optional)", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    QString category = chooseCategory();
    if (category.isEmpty()) return;
    t.category = category;


    store.add(t);
    refreshUI();
}

//Edit Expense Button Logic
void BudgetManager::onEditExpense()
{
    int row = ui->tableExpenses->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Select", "Select an expense first.");
        return;
    }

    Transaction &t = store.items[row];
    bool ok;

    t.amount = QInputDialog::getDouble(this, "Amount", "Expense amount:", t.amount, 0, 100000, 2, &ok);
    if (!ok) return;

    t.description = QInputDialog::getText(this, "Description", "Enter description: (Optional)", QLineEdit::Normal, t.description, &ok);
    if (!ok) return;

    QString category = chooseCategory(t.category);
    if (category.isEmpty()) return;
    t.category = category;


    refreshUI();
}


//Delete Expense Button Logic
void BudgetManager::onDeleteExpense()
{
    int row = ui->tableExpenses->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Select", "Select an expense first.");
        return;
    }

    store.remove(row);
    refreshUI();
}


double BudgetManager::totalSpent() const
{
    double sum = 0;
    for (const auto& t : store.items)
        sum += t.amount;
    return sum;
}

void BudgetManager::refreshUI()
{

    model->refresh();
    chart->updateBudgetChart(monthlyBudget, &store);

}
