#ifndef TRANSACTIONMODEL_H
#define TRANSACTIONMODEL_H

#include <QTableWidget>
#include "datastore.h"

class TransactionModel
{
public:
    // constructor: table is owned by the UI, store is owned by caller (BudgetManager)
    TransactionModel(QTableWidget* table, DataStore* store, double* monthlyBudget);
    ~TransactionModel();

    // Refresh table widget contents
    void refresh();

    // Clear table
    void clear();

    // number of rows currently represented
    int rowCount() const;

private:
    QTableWidget* m_table;
    DataStore* m_store;
    double* m_monthlyBudget;
};

#endif // TRANSACTIONMODEL_H
