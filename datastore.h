#ifndef DATASTORE_H
#define DATASTORE_H

#include "transaction.h"
#include <QVector>

class DataStore
{
public:
    void add(const Transaction& t)      { items.append(t); }
    void update(int idx, const Transaction& t) { if (idx >= 0 && idx < items.size()) items[idx] = t; }
    void remove(int idx)                { if (idx >= 0 && idx < items.size()) items.removeAt(idx); }

    QVector<Transaction> items;
};

#endif // DATASTORE_H
