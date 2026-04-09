#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <QString>
#include <QDate>

class Transaction
{
public:
    Transaction() = default;
    Transaction(QDate date, QString desc, QString category, double amount)
        : date(date), description(desc), category(category), amount(amount) {}

    QDate date;
    QString description;
    QString category;
    double amount;
};

#endif // TRANSACTION_H
