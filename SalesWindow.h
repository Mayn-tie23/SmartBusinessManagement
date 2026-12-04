
#pragma once

#include <QWidget>
#include <vector>
#include "Product.h"

class QTableWidget;
class QPushButton;

class SalesWindow : public QWidget {
public:
    explicit SalesWindow(QWidget* parent = nullptr);

private:
    QTableWidget* table;
    QPushButton* sellButton;
    QPushButton* historyButton;
    std::vector<Product> products;

    void refreshTable();
    void sellProduct();
    void showHistory();
};
