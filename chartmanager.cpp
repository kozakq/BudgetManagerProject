#include "chartmanager.h"
#include <QtCharts/QPieSeries>
#include <QtCharts/QChart>
#include <QMap>
#include <QColor>
#include <QGraphicsLayout>

// Manages and builds the chart UI showcasing full budget breakdown of expenses
ChartManager::ChartManager(QChartView* targetView, QObject* parent)
    : QObject(parent), view(targetView)
{
    chart = new QChart();
    series = new QPieSeries();

    chart->addSeries(series);
    chart->setMargins(QMargins(10, 10, 10, 10));
    chart->layout()->setContentsMargins(0, 0, 0, 0);

    // Chart legend labeling all included categories
    QLegend* legend = chart->legend();
    legend->setVisible(true);
    legend->setAlignment(Qt::AlignRight);
    legend->setMaximumWidth(160);
    legend->setBackgroundVisible(false);
    legend->setFont(QFont("Arial", 8));
    chart->setTitle("Budget Usage");

    if (view)
    {
        view->setChart(chart);
        view->setRenderHint(QPainter::Antialiasing);
    }
}

// Color list for legend labels
static QColor categoryColor(const QString& category)
{
    static QMap<QString, QColor> colors = {
        {"Rent", QColor("#e74c3c")},
        {"Food", QColor("#f39c12")},
        {"Transportation", QColor("#3498db")},
        {"Utilities", QColor("#9b59b6")},
        {"Entertainment", QColor("#1abc9c")},
        {"Investing", QColor("#2ecc71")},
        {"Other", QColor("#7f8c8d")},
        {"Remaining", QColor("#bdc3c7")}
    };

    return colors.value(category, QColor("#95a5a6"));
}


void ChartManager::updateBudgetChart(double budget, const DataStore* store)
{
    if (!series || !store || budget <= 0)
        return;

    series->clear();

    QMap<QString, double> categoryTotals;
    double totalSpent = 0.0;

    // Sum expenses by category
    for (const Transaction& t : store->items)
    {
        categoryTotals[t.category] += t.amount;
        totalSpent += t.amount;
    }
    series->setLabelsVisible(false);

    // Add category slices
    for (auto it = categoryTotals.begin(); it != categoryTotals.end(); ++it)
    {
        if (it.value() <= 0) continue;

        QString label =
            QString("%1\n$%2")
                .arg(it.key())
                .arg(it.value(), 0, 'f', 2);

        QPieSlice* slice = series->append(label, it.value());
        slice->setBrush(categoryColor(it.key()));
    }


    // Remaining budget slice
    double remaining = budget - totalSpent;

    QString remainingLabel = QString("Remaining\n$%1").arg(remaining, 0, 'f', 2);

    // Add hazard indication when remaining ≤ 0 + warning if close
    if (remaining <= 0) {
        chart->setBackgroundBrush(QColor("#FF6666"));   // red
        chart->setPlotAreaBackgroundBrush(QColor("#FF8888"));
        chart->setPlotAreaBackgroundVisible(true);
        chart->setToolTip("You have exceeded your budget. It is heavily recommended you cut back on something.");
    } else if (remaining <= budget * 0.1) {
        chart->setBackgroundBrush(QColor("#FF0"));   // yellow
        chart->setPlotAreaBackgroundBrush(QColor("#FFF29C"));
        chart->setPlotAreaBackgroundVisible(true);
        chart->setToolTip("You are close to exceeding your budget. It is recommended you keep this in mind.");
    } else {
        chart->setBackgroundBrush(Qt::NoBrush);
        chart->setPlotAreaBackgroundVisible(false);
        chart->setToolTip("");
    }



    QPieSlice* remainingSlice = series->append(remainingLabel, remaining);
    remainingSlice->setBrush(categoryColor("Remaining"));



    chart->setTitle("Budget by Category");
}

