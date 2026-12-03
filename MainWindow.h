
#pragma once

#include <QMainWindow>

class QPushButton;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(
        bool outputMode = false,
        QWidget* parent = nullptr
    );

private:
    bool outputMode;

    QPushButton* inventoryButton;
    QPushButton* salesButton;
    QPushButton* financeButton;
    QPushButton* reportsButton;

    void openInventory();
    void openSales();
    void openFinance();
    void openReports();
};
