
#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QStringList>
#include <QList>

class ReportsWindow : public QWidget {
public:
    explicit ReportsWindow(QWidget* parent = nullptr);

private:
    QVBoxLayout* mainLayout;

    void showSalesChart();
    void showRevenueChart();
    void showInventoryChart();

    void addLineChart(
        const QString& title,
        const QString& seriesName,
        const QStringList& categories,
        const QList<double>& values,
        bool wholeNumbers = false
    );
};
