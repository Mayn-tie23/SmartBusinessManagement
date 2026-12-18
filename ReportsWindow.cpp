#include "ReportsWindow.h"
#include "FinanceManager.h"
#include "InventoryManager.h"
#include "SalesManager.h"
#include <QtCharts/QCategoryAxis>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChartView>
#include <QtCharts/QValueAxis>
#include <QFile>
#include <QLabel>
#include <QPainter>
#include <QScrollArea>
#include <QVBoxLayout>
#include <map>
#include <algorithm>
#include <cmath>

ReportsWindow::ReportsWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Business Reports");
    resize(900, 750);
    auto* layout = new QVBoxLayout(this);
    auto* scroll = new QScrollArea(this);
    auto* content = new QWidget(scroll);
    mainLayout = new QVBoxLayout(content);
    FinanceManager finance;
    if (QFile::exists("transactions.csv") && !finance.loadFromCSV("transactions.csv")) {
        mainLayout->addWidget(new QLabel("Finance records could not be loaded.", content));
    } else {
        const double income = finance.calculateIncome();
        const double expenses = finance.calculateExpenses();
        const double profit = finance.calculateNetProfit();
        auto* summary = new QLabel(QString("Financial Summary\nIncome: $%1\nExpenses: $%2\nNet %3: $%4")
            .arg(income, 0, 'f', 2).arg(expenses, 0, 'f', 2)
            .arg(profit >= 0 ? "Profit" : "Loss").arg(std::abs(profit), 0, 'f', 2), content);
        summary->setStyleSheet("font-weight: bold; padding: 8px;");
        mainLayout->addWidget(summary);
    }
    showSalesChart();
    showRevenueChart();
    showInventoryChart();
    scroll->setWidget(content);
    scroll->setWidgetResizable(true);
    layout->addWidget(scroll);
}

void ReportsWindow::addLineChart(const QString& title, const QString& seriesName,
    const QStringList& categories, const QList<double>& values, bool wholeNumbers) {
    auto* series = new QtCharts::QLineSeries();
    series->setName(seriesName);
    double maximum = 0.0;
    for (int i = 0; i < values.size(); ++i) {
        series->append(i + 1, values[i]);
        maximum = std::max(maximum, values[i]);
    }
    auto* chart = new QtCharts::QChart();
    chart->addSeries(series);
    chart->setTitle(title);
    chart->setAnimationOptions(QtCharts::QChart::SeriesAnimations);
    auto* axisX = new QtCharts::QCategoryAxis();
    axisX->setRange(0, std::max(1, values.size()));
    for (int i = 0; i < categories.size(); ++i) axisX->append(categories[i], i + 1);
    axisX->setLabelsPosition(QtCharts::QCategoryAxis::AxisLabelsPositionOnValue);
    auto* axisY = new QtCharts::QValueAxis();
    axisY->setRange(0, maximum > 0 ? maximum * 1.2 : 10);
    axisY->setLabelFormat(wholeNumbers ? "%.0f" : "%.2f");
    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisX);
    series->attachAxis(axisY);
    auto* view = new QtCharts::QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    view->setMinimumHeight(280);
    mainLayout->addWidget(view);
}

void ReportsWindow::showSalesChart() {
    InventoryManager inventory;
    if (!inventory.loadFromCSV("inventory.csv")) return;
    SalesManager sales(inventory);
    if (QFile::exists("sales.csv") && !sales.loadFromCSV("sales.csv")) return;
    std::map<int, double> units;
    for (const auto& sale : sales.getSales()) units[sale.getProductId()] += sale.getQuantity();
    QStringList labels; QList<double> values;
    for (const auto& item : units) { labels << QString("Product %1").arg(item.first); values << item.second; }
    if (values.isEmpty()) { labels << "No Data"; values << 0; }
    addLineChart("Sales - Units Sold by Product", "Units Sold", labels, values, true);
}

void ReportsWindow::showRevenueChart() {
    InventoryManager inventory;
    if (!inventory.loadFromCSV("inventory.csv")) return;
    SalesManager sales(inventory);
    if (QFile::exists("sales.csv") && !sales.loadFromCSV("sales.csv")) return;
    std::map<int, double> revenue;
    for (const auto& sale : sales.getSales()) revenue[sale.getProductId()] += sale.getTotal();
    QStringList labels; QList<double> values;
    for (const auto& item : revenue) { labels << QString("Product %1").arg(item.first); values << item.second; }
    if (values.isEmpty()) { labels << "No Data"; values << 0; }
    addLineChart("Sales Revenue by Product", "Revenue", labels, values);
}

void ReportsWindow::showInventoryChart() {
    InventoryManager inventory;
    if (!inventory.loadFromCSV("inventory.csv")) return;
    QStringList labels; QList<double> values;
    for (const auto& product : inventory.getProducts()) {
        labels << QString::fromStdString(product.getName());
        values << product.getQuantity();
    }
    if (values.isEmpty()) { labels << "No Data"; values << 0; }
    addLineChart("Inventory - Remaining Stock", "Stock", labels, values, true);
}
