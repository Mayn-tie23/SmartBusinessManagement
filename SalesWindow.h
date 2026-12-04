#pragma once

#include <QWidget>
#include "InventoryManager.h"
#include "SalesManager.h"

class QTableWidget;
class QPushButton;

class SalesWindow : public QWidget {
public:
    explicit SalesWindow(QWidget* parent = nullptr);

private:
    InventoryManager inventory;
    SalesManager* sales{};
    QTableWidget* table{};
    QPushButton* sellButton{};
    QPushButton* historyButton{};

    void refreshTable();
    void sellProduct();
    void showHistory();
};
