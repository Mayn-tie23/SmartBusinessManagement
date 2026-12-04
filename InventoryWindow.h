#pragma once

#include <QWidget>
#include "InventoryManager.h"

class QTableWidget;
class QPushButton;

class InventoryWindow : public QWidget {
public:
    explicit InventoryWindow(QWidget* parent = nullptr);

private:
    InventoryManager inventory;
    QTableWidget* productTable{};
    QPushButton* addButton{};
    QPushButton* stockButton{};
    QPushButton* removeButton{};
    QPushButton* saveButton{};
    QPushButton* loadButton{};

    void refreshTable();
    void addProduct();
    void updateStock();
    void removeProduct();
    void saveInventory();
    void loadInventory();
};
