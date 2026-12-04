#pragma once

#include <QWidget>
#include "InventoryManager.h"
#include "SalesManager.h"
#include <memory>

class QTableWidget;
class QPushButton;

class SalesWindow : public QWidget {
public:
    explicit SalesWindow(QWidget* parent = nullptr);

private:
    InventoryManager inventory;
    std::unique_ptr<SalesManager> sales;
    QTableWidget* table{};
    QPushButton* sellButton{};
    QPushButton* historyButton{};

    void refreshTable();
    void sellProduct();
    void showHistory();
};
