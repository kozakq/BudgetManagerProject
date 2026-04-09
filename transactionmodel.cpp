#include "transactionmodel.h"

#include <QTableWidgetItem>
#include <QHeaderView>

TransactionModel::TransactionModel(QTableWidget* table, DataStore* store, double* monthlyBudget)
    : m_table(table), m_store(store), m_monthlyBudget(monthlyBudget)
{
    if (!m_table) return;

    // Configure table columns and headers
    m_table->setColumnCount(4);
    QStringList headers = { "Date", "Description", "Category", "Amount" };
    m_table->setHorizontalHeaderLabels(headers);

    // Table selection behavior & UX design
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->verticalHeader()->setVisible(false);
}

TransactionModel::~TransactionModel()
{

}

void TransactionModel::refresh()
{
    if (!m_table || !m_store) return;

    m_table->setRowCount(m_store->items.size());

    for (int row = 0; row < m_store->items.size(); ++row) {
        const Transaction &t = m_store->items.at(row);

        // Date
        QTableWidgetItem *dateItem = new QTableWidgetItem(t.date.toString("yyyy-MM-dd"));
        dateItem->setFlags(dateItem->flags() & ~Qt::ItemIsEditable);
        dateItem->setTextAlignment(Qt::AlignCenter | Qt::AlignVCenter);

        // Description
        QTableWidgetItem *descItem = new QTableWidgetItem(t.description);

        // Category
        QTableWidgetItem *catItem = new QTableWidgetItem(t.category);


        // Amount + hazard icon if over recommended limit
        QTableWidgetItem *amtItem = new QTableWidgetItem(QString::number(t.amount, 'f', 2));
        if (m_monthlyBudget && *m_monthlyBudget > 0)
        {
            double limit = 0.0;
            // Monthly budget category limits based off Milwaukee data + some leeway
            if (t.category == "Rent")            limit = (*m_monthlyBudget) * 0.40;
            else if (t.category == "Food")       limit = (*m_monthlyBudget) * 0.15;
            else if (t.category == "Transportation") limit = (*m_monthlyBudget) * 0.15;
            else if (t.category == "Utilities")  limit = (*m_monthlyBudget) * 0.05;
            else if (t.category == "Entertainment") limit = (*m_monthlyBudget) * 0.10;

            if (limit > 0 && t.amount >= limit)
            {
                amtItem->setIcon(QIcon("C:\\Users\\kozakq\\Downloads\\hazard.png"));
                amtItem->setToolTip("This expense exceeds the recommended limit for this category.");
            }
        }
        amtItem->setFlags(amtItem->flags() & ~Qt::ItemIsEditable);
        amtItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        m_table->setItem(row, 0, dateItem);
        m_table->setItem(row, 1, descItem);
        m_table->setItem(row, 2, catItem);
        m_table->setItem(row, 3, amtItem);
    }

    // If zero rows, headers visible
    if (m_store->items.isEmpty()) {
        m_table->setRowCount(0);
    }

    // Resize columns to contents
    m_table->resizeColumnsToContents();
}

void TransactionModel::clear()
{
    if (!m_table) return;
    m_table->clearContents();
    m_table->setRowCount(0);
}

int TransactionModel::rowCount() const
{
    return m_store ? m_store->items.size() : 0;
}


