#include "SalesWindow.h"
#include "FinanceManager.h"
#include "Transaction.h"

#include <QDate>
#include <QDateTime>
#include <QFile>
#include <QHeaderView>
#include <QInputDialog>
#include <QAbstractItemView>
#include "Sale.h"
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextStream>
#include <QVBoxLayout>

#include <algorithm>

SalesWindow::SalesWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Sales Management");
    resize(700, 450);

    inventory.loadFromCSV("inventory.csv");
    sales = std::make_unique<SalesManager>(inventory);

    if (QFile::exists("sales.csv") && !sales->loadFromCSV("sales.csv"))
        QMessageBox::warning(this, "Sales data", "sales.csv could not be loaded.");

    auto* layout = new QVBoxLayout(this);
    table = new QTableWidget(0, 4, this);
    table->setHorizontalHeaderLabels({"ID", "Product", "Price", "Stock"});
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    sellButton = new QPushButton("Sell Product", this);
    historyButton = new QPushButton("Sales History", this);
    layout->addWidget(table);
    layout->addWidget(sellButton);
    layout->addWidget(historyButton);
    connect(sellButton, &QPushButton::clicked, this, [this] { sellProduct(); });
    connect(historyButton, &QPushButton::clicked, this, [this] { showHistory(); });
    refreshTable();
}

void SalesWindow::refreshTable() {
    inventory.loadFromCSV("inventory.csv");
    const auto& products = inventory.getProducts();
    table->setRowCount(static_cast<int>(products.size()));
    for (int i = 0; i < static_cast<int>(products.size()); ++i) {
        const auto& p = products[static_cast<size_t>(i)];
        table->setItem(i, 0, new QTableWidgetItem(QString::number(p.getId())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(p.getName())));
        table->setItem(i, 2, new QTableWidgetItem(QString::number(p.getPrice(), 'f', 2)));
        table->setItem(i, 3, new QTableWidgetItem(QString::number(p.getQuantity())));
    }
}

void SalesWindow::sellProduct() {
    const int row = table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Sales", "Select a product first.");
        return;
    }
    const int productId = table->item(row, 0)->text().toInt();
    inventory.loadFromCSV("inventory.csv");
    Product* product = inventory.findProduct(productId);
    if (!product) {
        QMessageBox::warning(this, "Sales", "The selected product no longer exists.");
        refreshTable();
        return;
    }

    bool ok = false;
    const int quantity = QInputDialog::getInt(this, "Sell Product", "Quantity:", 1, 1, product->getQuantity(), 1, &ok);
    if (!ok) return;

    int saleId = 1;
    for (const auto& existing : sales->getSales())
        saleId = std::max(saleId, existing.getSaleId() + 1);

    const double unitPrice = product->getPrice();
    const double total = unitPrice * quantity;
    const QString date = QDate::currentDate().toString(Qt::ISODate);
    if (!sales->recordSale(Sale(saleId, productId, quantity, unitPrice, date.toStdString()))) {
        QMessageBox::warning(this, "Sale failed", "The sale could not be recorded. Check stock and sale details.");
        return;
    }

    if (!inventory.saveToCSV("inventory.csv") || !sales->saveToCSV("sales.csv")) {
        QMessageBox::critical(this, "Save warning",
            "The sale was recorded in memory, but inventory.csv or sales.csv could not be saved. Check file permissions.");
        refreshTable();
        return;
    }

    FinanceManager finance;
    if (QFile::exists("transactions.csv") && !finance.loadFromCSV("transactions.csv")) {
        QMessageBox::warning(this, "Finance warning",
            "The sale was saved, but transactions.csv could not be loaded. Add the sales income manually in Finance.");
        refreshTable();
        return;
    }
    int transactionId = 1;
    for (const auto& transaction : finance.getTransactions())
        transactionId = std::max(transactionId, transaction.getId() + 1);

    if (!finance.addTransaction(Transaction(transactionId, TransactionType::Income,
            total, "Sales", date.toStdString())) ||
        !finance.saveToCSV("transactions.csv")) {
        QMessageBox::warning(this, "Finance warning",
            "The sale and inventory were saved, but sales income could not be added to transactions.csv.");
    } else {
        QMessageBox::information(this, "Sale completed",
            QString("Sale total: %1\nStock and finance records updated.").arg(total, 0, 'f', 2));
    }
    refreshTable();
}

void SalesWindow::showHistory() {
    const auto& history = sales->getSales();
    if (history.empty()) {
        QMessageBox::information(this, "Sales History", "No sales recorded yet.");
        return;
    }
    QString output;
    for (const auto& sale : history) {
        output += QString("Sale %1 | Product %2 | Qty %3 | Total %4 | %5\n")
            .arg(sale.getSaleId()).arg(sale.getProductId()).arg(sale.getQuantity())
            .arg(sale.getTotal(), 0, 'f', 2)
            .arg(QString::fromStdString(sale.getDate()));
    }
    QMessageBox::information(this, "Sales History", output);
}
