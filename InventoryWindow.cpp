#include "InventoryWindow.h"

#include <QColor>
#include <QHeaderView>
#include <QInputDialog>
#include <QLineEdit>
#include <QAbstractItemView>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QHBoxLayout>

InventoryWindow::InventoryWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Inventory Management");
    resize(850, 550);
    auto* main = new QVBoxLayout(this);
    productTable = new QTableWidget(0, 4, this);
    productTable->setHorizontalHeaderLabels({"ID", "Product", "Price", "Quantity"});
    productTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    productTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    productTable->setSelectionMode(QAbstractItemView::SingleSelection);
    productTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    main->addWidget(productTable);

    auto* buttons = new QHBoxLayout();
    addButton = new QPushButton("Add Product", this);
    stockButton = new QPushButton("Update Stock", this);
    removeButton = new QPushButton("Remove Product", this);
    saveButton = new QPushButton("Save CSV", this);
    loadButton = new QPushButton("Load CSV", this);
    for (auto* button : {addButton, stockButton, removeButton, saveButton, loadButton})
        buttons->addWidget(button);
    main->addLayout(buttons);

    connect(addButton, &QPushButton::clicked, this, [this] { addProduct(); });
    connect(stockButton, &QPushButton::clicked, this, [this] { updateStock(); });
    connect(removeButton, &QPushButton::clicked, this, [this] { removeProduct(); });
    connect(saveButton, &QPushButton::clicked, this, [this] { saveInventory(); });
    connect(loadButton, &QPushButton::clicked, this, [this] { loadInventory(); });
    loadInventory();
}

void InventoryWindow::refreshTable() {
    const auto& products = inventory.getProducts();
    productTable->setRowCount(static_cast<int>(products.size()));
    for (int i = 0; i < static_cast<int>(products.size()); ++i) {
        const auto& p = products[static_cast<size_t>(i)];
        productTable->setItem(i, 0, new QTableWidgetItem(QString::number(p.getId())));
        productTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(p.getName())));
        productTable->setItem(i, 2, new QTableWidgetItem(QString::number(p.getPrice(), 'f', 2)));
        productTable->setItem(i, 3, new QTableWidgetItem(QString::number(p.getQuantity())));
        if (p.isLowStock()) {
            for (int col = 0; col < 4; ++col)
                productTable->item(i, col)->setBackground(QColor(255, 220, 220));
        }
    }
}

void InventoryWindow::addProduct() {
    bool ok = false;
    const int id = QInputDialog::getInt(this, "Product ID", "Enter ID:", 1, 1, 1000000, 1, &ok);
    if (!ok) return;
    const QString name = QInputDialog::getText(this, "Product Name", "Enter name:", QLineEdit::Normal, {}, &ok).trimmed();
    if (!ok) return;
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Invalid name", "Product name cannot be empty.");
        return;
    }
    const double price = QInputDialog::getDouble(this, "Product Price", "Enter price:", 0.01, 0.01, 1000000000, 2, &ok);
    if (!ok) return;
    const int quantity = QInputDialog::getInt(this, "Quantity", "Enter quantity:", 0, 0, 1000000, 1, &ok);
    if (!ok) return;
    if (!inventory.addProduct(Product(id, name.toStdString(), price, quantity))) {
        QMessageBox::warning(this, "Duplicate ID", "A product with this ID already exists.");
        return;
    }
    if (!inventory.saveToCSV("inventory.csv")) {
        inventory.removeProduct(id);
        QMessageBox::critical(this, "Save failed", "Product was not added because inventory.csv could not be saved.");
        return;
    }
    refreshTable();
}

void InventoryWindow::updateStock() {
    const int row = productTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Selection", "Select a product first.");
        return;
    }
    const int id = productTable->item(row, 0)->text().toInt();
    const int current = productTable->item(row, 3)->text().toInt();
    bool ok = false;
    const int quantity = QInputDialog::getInt(this, "Update Stock", "New total quantity:", current, 0, 1000000, 1, &ok);
    if (!ok) return;
    if (!inventory.updateStock(id, quantity)) {
        QMessageBox::warning(this, "Stock update failed", "The stock quantity could not be updated.");
        return;
    }
    if (!inventory.saveToCSV("inventory.csv")) {
        inventory.updateStock(id, current);
        QMessageBox::critical(this, "Save failed", "Stock was restored because inventory.csv could not be saved.");
        return;
    }
    refreshTable();
}

void InventoryWindow::removeProduct() {
    const int row = productTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Selection", "Select a product first.");
        return;
    }
    const int id = productTable->item(row, 0)->text().toInt();
    if (QMessageBox::question(this, "Remove Product", "Delete selected product?") != QMessageBox::Yes)
        return;
    if (!inventory.removeProduct(id)) {
        QMessageBox::warning(this, "Remove failed", "The product could not be removed.");
        return;
    }
    if (!inventory.saveToCSV("inventory.csv")) {
        QMessageBox::critical(this, "Save failed", "Could not save the updated inventory. Restore the product from your backup if needed.");
        return;
    }
    refreshTable();
}

void InventoryWindow::saveInventory() {
    if (!inventory.saveToCSV("inventory.csv")) {
        QMessageBox::critical(this, "Save failed", "Could not save inventory.csv.");
        return;
    }
    QMessageBox::information(this, "Saved", "Inventory saved to inventory.csv.");
}
void InventoryWindow::loadInventory() {
    if (!inventory.loadFromCSV("inventory.csv")) {
        QMessageBox::warning(this, "Load failed", "Could not load inventory.csv.");
        return;
    }
    refreshTable();
}
