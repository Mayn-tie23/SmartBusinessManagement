#pragma once

#include <QWidget>
#include "FinanceManager.h"

class QComboBox;
class QDoubleSpinBox;
class QLineEdit;
class QLabel;
class QPushButton;
class QTableWidget;
class QVBoxLayout;

class FinanceWindow : public QWidget {
    Q_OBJECT
public:
    explicit FinanceWindow(QWidget* parent = nullptr);

private:
    FinanceManager finance;
    QComboBox* typeInput{};
    QDoubleSpinBox* amountInput{};
    QLineEdit* categoryInput{};
    QTableWidget* transactionTable{};
    QVBoxLayout* categoryLayout{};
    QLabel* incomeLabel{};
    QLabel* expensesLabel{};
    QLabel* profitLabel{};
    QLabel* percentageSummary{};
    QLabel* resultLabel{};

    void loadTransactions();
    void addTransaction();
    void refreshTransactions();
    void refreshSummary();
    void addAllocationCategory();
    void calculateAllocation();
};
