#ifndef CHARTMANAGER_H
#define CHARTMANAGER_H

#include <QObject>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include "datastore.h"

    class ChartManager : public QObject
{
    Q_OBJECT

public:
    ChartManager(QChartView* targetView, QObject* parent = nullptr);

    // Budget usage pie chart
    void updateBudgetChart(double budget, const DataStore* store);

private:
    QChartView* view;
    QChart* chart;
    QPieSeries* series;
};

#endif // CHARTMANAGER_H
