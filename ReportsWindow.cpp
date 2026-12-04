
#include "ReportsWindow.h"
#include "Product.h"

#include <QScrollArea>
#include <QFile>
#include <QTextStream>
#include <QPainter>
#include <QPen>
#include <QStringList>

#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

#include <map>
#include <algorithm>
#include <exception>

ReportsWindow::ReportsWindow(QWidget* parent)
    : QWidget(parent) {

    setWindowTitle("Business Reports");
    resize(900, 700);

    auto* layout = new QVBoxLayout(this);
    auto* scroll = new QScrollArea(this);
    auto* content = new QWidget(scroll);

    mainLayout = new QVBoxLayout(content);

    showSalesChart();
    showRevenueChart();
    showInventoryChart();

    scroll->setWidget(content);
    scroll->setWidgetResizable(true);
    layout->addWidget(scroll);
}

// Draw red line graphs with dots
void ReportsWindow::addLineChart(
    const QString& title,
    const QString& seriesName,
    const QStringList& categories,
    const QList<double>& values,
    bool wholeNumbers
) {
    auto* series = new QLineSeries();
    series->setName(seriesName);

    double maximum = 0;

    for (int i = 0; i < values.size(); ++i) {
        series->append(i + 1, values[i]);
        maximum = std::max(maximum, values[i]);
    }

    series->setPen(QPen(QColor("#E64B3C"), 3));
    series->setPointsVisible(true);

    auto* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(title);
    chart->setAnimationOptions(QChart::SeriesAnimations);

    auto* axisX = new QValueAxis();
    axisX->setRange(0, std::max(2, int(values.size()) + 1));
    axisX->setTickCount(std::max(3, int(values.size()) + 2));
    axisX->setLabelFormat("%.0f");
    axisX->setTitleText("Data Point");

    auto* axisY = new QValueAxis();
    axisY->setRange(0, maximum > 0 ? maximum * 1.2 : 10);
    axisY->setLabelFormat(wholeNumbers ? "%.0f" : "%.2f");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    series->attachAxis(axisX);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);

    auto* view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    view->setMinimumHeight(280);

    mainLayout->addWidget(view);
}

// Sales - Units Sold
void ReportsWindow::showSalesChart() {
    QFile file("sales_history.csv");
    std::map<int, double> sales;

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);

        while (!in.atEnd()) {
            QStringList parts = in.readLine().split(',');

            if (parts.size() != 4)
                continue;

            bool idOK = false;
            bool quantityOK = false;

            int id = parts[1].toInt(&idOK);
            int quantity = parts[2].toInt(&quantityOK);

            if (idOK && quantityOK && quantity > 0)
                sales[id] += quantity;
        }
    }

    QStringList categories;
    QList<double> values;

    for (const auto& item : sales) {
        categories << QString("Product %1").arg(item.first);
        values << item.second;
    }

    if (values.isEmpty()) {
        categories << "No Data";
        values << 0;
    }

    addLineChart(
        "Sales - Units Sold",
        "Units Sold",
        categories,
        values,
        true
    );
}

// Finance - Sales Revenue
void ReportsWindow::showRevenueChart() {
    QFile file("sales_history.csv");
    std::map<int, double> revenue;

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);

        while (!in.atEnd()) {
            QStringList parts = in.readLine().split(',');

            if (parts.size() != 4)
                continue;

            bool idOK = false;
            bool amountOK = false;

            int id = parts[1].toInt(&idOK);
            double amount = parts[3].toDouble(&amountOK);

            if (idOK && amountOK && amount >= 0)
                revenue[id] += amount;
        }
    }

    QStringList categories;
    QList<double> values;

    for (const auto& item : revenue) {
        categories << QString("Product %1").arg(item.first);
        values << item.second;
    }

    if (values.isEmpty()) {
        categories << "No Data";
        values << 0;
    }

    addLineChart(
        "Finance - Sales Revenue",
        "Revenue",
        categories,
        values
    );
}

// Inventory - Remaining Stock
void ReportsWindow::showInventoryChart() {
    QStringList categories;
    QList<double> values;

    try {
        auto products = loadInventoryFromCSV("inventory.csv");

        for (const auto& product : products) {
            categories << QString::fromStdString(
                product.getName()
            );

            values << product.getQuantity();
        }
    }
    catch (const std::exception&) {
        // Show an empty chart if inventory cannot load.
    }

    if (values.isEmpty()) {
        categories << "No Data";
        values << 0;
    }

    addLineChart(
        "Inventory - Remaining Stock",
        "Stock",
        categories,
        values,
        true
    );
}
