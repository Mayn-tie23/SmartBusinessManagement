
#include "DemoWindow.h"
#include "Product.h"
#include "SalesManager.h"
#include "FinanceManager.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QScrollArea>
#include <QPainter>
#include <QPen>
#include <QColor>

#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>

#include <vector>

DemoWindow::DemoWindow(const QString& section, QWidget* parent)
    : QWidget(parent) {

    setWindowTitle(section + " - Example Output");
    resize(850, 650);

    auto* outerLayout = new QVBoxLayout(this);

    auto* title = new QLabel(section + " Demonstration", this);
    title->setStyleSheet(
        "font-size: 20px; font-weight: bold;");
    outerLayout->addWidget(title);

    // Example values stored directly in C++.
    // Real CSV files are never modified.
    std::vector<Product> products = {
        Product(1, "Rice", 5.0, 10),
        Product(2, "Sugar", 4.0, 15),
        Product(3, "Milk", 3.0, 8)
    };

    if (section == "Inventory") {
        auto* table = new QTableWidget(3, 4, this);

        table->setHorizontalHeaderLabels(
            { "ID", "Product", "Price", "Stock" });

        for (int i = 0; i < 3; ++i) {
            table->setItem(i, 0, new QTableWidgetItem(
                QString::number(products[i].getId())));

            table->setItem(i, 1, new QTableWidgetItem(
                QString::fromStdString(products[i].getName())));

            table->setItem(i, 2, new QTableWidgetItem(
                QString::number(products[i].getPrice(), 'f', 2)));

            table->setItem(i, 3, new QTableWidgetItem(
                QString::number(products[i].getQuantity())));
        }

        table->horizontalHeader()->setStretchLastSection(true);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        outerLayout->addWidget(table);
    }

    else if (section == "Sales") {
        double total = 0.0;
        bool success = SalesManager::sell(products, 1, 2, total);

        QString result = success
            ? QString("Product: Rice\n"
                "Quantity sold: 2\n"
                "Unit price: 5.00\n"
                "Sales total: %1\n"
                "Remaining stock: %2")
            .arg(total, 0, 'f', 2)
            .arg(products[0].getQuantity())
            : "Example sale failed.";

        outerLayout->addWidget(new QLabel(result, this));
    }

    else if (section == "Finance") {
        FinanceManager finance;

        double income = 1000.0;
        double expenses = 400.0;
        double profit = finance.calculateNetProfit(income, expenses);

        auto* result = new QLabel(
            QString("Income: %1\nExpenses: %2\nNet Profit: %3")
            .arg(income, 0, 'f', 2)
            .arg(expenses, 0, 'f', 2)
            .arg(profit, 0, 'f', 2),
            this);

        outerLayout->addWidget(result);
    }

    else if (section == "Reports") {
        auto* scroll = new QScrollArea(this);
        auto* content = new QWidget(scroll);
        auto* chartLayout = new QVBoxLayout(content);

        // Reusable line graph with red dots.
        auto addGraph = [&](const QString& heading,
            const QStringList& names,
            const QList<double>& values) {

                auto* series = new QLineSeries();
                series->setName(heading);
                series->setPen(QPen(QColor("#E64B3C"), 3));
                series->setPointsVisible(true);

                double maximum = 0.0;

                for (int i = 0; i < values.size(); ++i) {
                    series->append(i, values[i]);
                    if (values[i] > maximum)
                        maximum = values[i];
                }

                auto* chart = new QChart();
                chart->addSeries(series);
                chart->setTitle(heading);

                auto* axisX = new QBarCategoryAxis();
                axisX->append(names);
                chart->addAxis(axisX, Qt::AlignBottom);
                series->attachAxis(axisX);

                auto* axisY = new QValueAxis();
                axisY->setRange(0, maximum > 0 ? maximum * 1.2 : 10);
                axisY->setLabelFormat("%.2f");
                chart->addAxis(axisY, Qt::AlignLeft);
                series->attachAxis(axisY);

                chart->legend()->hide();

                auto* view = new QChartView(chart, content);
                view->setRenderHint(QPainter::Antialiasing);
                view->setMinimumHeight(260);

                chartLayout->addWidget(view);
            };

        // Example inventory results.
        QStringList productNames;
        QList<double> stockValues;

        for (const auto& p : products) {
            productNames << QString::fromStdString(p.getName());
            stockValues << p.getQuantity();
        }

        addGraph("Inventory - Remaining Stock",
            productNames, stockValues);

        // Example sales results.
        std::vector<Product> salesProducts = products;
        double riceTotal = 0.0;
        double sugarTotal = 0.0;
        double milkTotal = 0.0;

        SalesManager::sell(salesProducts, 1, 2, riceTotal);
        SalesManager::sell(salesProducts, 2, 3, sugarTotal);
        SalesManager::sell(salesProducts, 3, 1, milkTotal);

        addGraph("Sales - Units Sold",
            productNames, { 2.0, 3.0, 1.0 });

        // Calculate revenue using actual example sales.
        addGraph("Finance - Sales Revenue",
            productNames,
            { riceTotal, sugarTotal, milkTotal });

        scroll->setWidget(content);
        scroll->setWidgetResizable(true);
        outerLayout->addWidget(scroll);
    }
}
