
#include "SalesWindow.h"
#include "FinanceManager.h"
#include "SalesManager.h"

#include <QVBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QInputDialog>
#include <QMessageBox>
#include <QDateTime>
#include <QHeaderView>
#include <QTextStream>
#include <QFile>
#include <QAbstractItemView>

#include <exception>

SalesWindow::SalesWindow(QWidget* parent)
    : QWidget(parent) {

    setWindowTitle("Sales Management");
    resize(650, 400);

    auto* layout = new QVBoxLayout(this);

    table = new QTableWidget(0, 4, this);
    table->setHorizontalHeaderLabels(
        { "ID", "Product", "Price", "Stock" });
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setStretchLastSection(true);

    sellButton = new QPushButton("Sell Product", this);
    historyButton = new QPushButton("Sales History", this);

    layout->addWidget(table);
    layout->addWidget(sellButton);
    layout->addWidget(historyButton);

    connect(sellButton, &QPushButton::clicked,
        this, [this]() { sellProduct(); });

    connect(historyButton, &QPushButton::clicked,
        this, [this]() { showHistory(); });

    refreshTable();
}

void SalesWindow::refreshTable() {
    try {
        products = loadInventoryFromCSV("inventory.csv");
    }
    catch (const std::exception& e) {
        QMessageBox::warning(this, "Inventory Error", e.what());
        return;
    }

    table->setRowCount(static_cast<int>(products.size()));

    for (int i = 0; i < static_cast<int>(products.size()); ++i) {
        const auto& p = products[i];

        table->setItem(i, 0,
            new QTableWidgetItem(QString::number(p.getId())));
        table->setItem(i, 1,
            new QTableWidgetItem(QString::fromStdString(p.getName())));
        table->setItem(i, 2,
            new QTableWidgetItem(QString::number(p.getPrice(), 'f', 2)));
        table->setItem(i, 3,
            new QTableWidgetItem(QString::number(p.getQuantity())));
    }
}

void SalesWindow::sellProduct() {
    int row = table->currentRow();

    if (row < 0 || row >= static_cast<int>(products.size())) {
        QMessageBox::warning(this, "Sales", "Select a product first.");
        return;
    }

    try {
        // Reload the latest inventory before selling.
        products = loadInventoryFromCSV("inventory.csv");

        int id = table->item(row, 0)->text().toInt();

        for (auto& p : products) {
            if (p.getId() != id)
                continue;

            bool ok = false;
            int quantity = QInputDialog::getInt(
                this, "Sell Product", "Quantity:",
                1, 1, 1000000, 1, &ok);

            if (!ok)
                return;

            if (quantity > p.getQuantity()) {
                QMessageBox::warning(this, "Sales",
                    "Not enough stock.");
                return;
            }

            double total = 0.0;

            if (!SalesManager::sell(products, id, quantity, total)) {
                QMessageBox::warning(this, "Sales", "Sale failed.");
                return;
            }
            FinanceManager finance;
            double profit = finance.calculateNetProfit(total, 0.0);
            

            saveInventoryToCSV(products, "inventory.csv");

            QFile file("sales_history.csv");
            if (file.open(QIODevice::Append | QIODevice::Text)) {
                QTextStream out(&file);
                out << QDateTime::currentDateTime().toString(Qt::ISODate)
                    << "," << p.getId()
                    << "," << quantity
                    << "," << QString::number(total, 'f', 2)
                    << "\n";
            }
            else {
                QMessageBox::warning(this, "Sales",
                    "Sale saved, but history could not be recorded.");
            }

            QMessageBox::information(this, "Sale Completed",
                "Sales Income: " + QString::number(total, 'f', 2) +
                "\nIncome Before Expenses: " + QString::number(profit, 'f', 2));

            refreshTable();
            return;
        }

        QMessageBox::warning(this, "Sales",
            "Product no longer exists.");
        refreshTable();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Sales Error", e.what());
    }
}

void SalesWindow::showHistory() {
    QFile file("sales_history.csv");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::information(this, "Sales History",
            "No sales recorded yet.");
        return;
    }

    QString history = QString::fromUtf8(file.readAll());

    QMessageBox::information(this, "Sales History",
        history.isEmpty() ? "No sales recorded yet." : history);
}
