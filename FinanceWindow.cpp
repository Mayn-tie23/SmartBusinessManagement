#include "FinanceWindow.h"
#include "AllocationManager.h"
#include "Transaction.h"

#include <QComboBox>
#include <QDate>
#include <QDoubleSpinBox>
#include <QFile>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <QSet>

#include <algorithm>

namespace {
constexpr auto TRANSACTIONS_FILE = "transactions.csv";
}

FinanceWindow::FinanceWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Financial Management");
    resize(850, 650);

    auto* main = new QVBoxLayout(this);
    auto* entryForm = new QFormLayout();

    typeInput = new QComboBox(this);
    typeInput->addItem("Income");
    typeInput->addItem("Expense");

    amountInput = new QDoubleSpinBox(this);
    amountInput->setRange(0.01, 1000000000.0);
    amountInput->setDecimals(2);
    amountInput->setPrefix("$ ");

    categoryInput = new QLineEdit(this);
    categoryInput->setPlaceholderText("e.g. Sales, Rent, Utilities");

    entryForm->addRow("Transaction type:", typeInput);
    entryForm->addRow("Amount:", amountInput);
    entryForm->addRow("Category:", categoryInput);
    main->addLayout(entryForm);

    auto* addButton = new QPushButton("Add Transaction", this);
    main->addWidget(addButton);

    transactionTable = new QTableWidget(0, 5, this);
    transactionTable->setHorizontalHeaderLabels(
        {"ID", "Type", "Amount", "Category", "Date"});
    transactionTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    transactionTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    transactionTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    main->addWidget(transactionTable);

    incomeLabel = new QLabel(this);
    expensesLabel = new QLabel(this);
    profitLabel = new QLabel(this);
    main->addWidget(incomeLabel);
    main->addWidget(expensesLabel);
    main->addWidget(profitLabel);

    auto* allocationTitle = new QLabel("Net Profit Allocation", this);
    main->addWidget(allocationTitle);
    categoryLayout = new QVBoxLayout();
    main->addLayout(categoryLayout);

    auto* allocationButtons = new QHBoxLayout();
    auto* addCategoryButton = new QPushButton("Add Allocation Category", this);
    auto* calculateButton = new QPushButton("Calculate Allocation", this);
    allocationButtons->addWidget(addCategoryButton);
    allocationButtons->addWidget(calculateButton);
    main->addLayout(allocationButtons);

    percentageSummary = new QLabel(this);
    percentageSummary->setWordWrap(true);
    resultLabel = new QLabel("Add transactions and set allocation percentages.", this);
    resultLabel->setWordWrap(true);
    main->addWidget(percentageSummary);
    main->addWidget(calculateButton);
    main->addWidget(resultLabel);

    connect(addButton, &QPushButton::clicked, this, [this] { addTransaction(); });
    connect(addCategoryButton, &QPushButton::clicked, this, [this] { addAllocationCategory(); });
    connect(calculateButton, &QPushButton::clicked, this, [this] { calculateAllocation(); });

    loadTransactions();
    addAllocationCategory();
    refreshSummary();
}

void FinanceWindow::loadTransactions() {
    if (!QFile::exists(TRANSACTIONS_FILE)) {
        refreshTransactions();
        return;
    }
    if (!finance.loadFromCSV(TRANSACTIONS_FILE)) {
        QMessageBox::warning(this, "Finance data",
            "transactions.csv could not be read. Check its header and contents.");
    }
    refreshTransactions();
}

void FinanceWindow::addTransaction() {
    const QString category = categoryInput->text().trimmed();
    const double amount = amountInput->value();

    if (category.isEmpty() || amount <= 0.0) {
        QMessageBox::warning(this, "Invalid transaction",
            "Enter a category and an amount greater than zero.");
        return;
    }

    int nextId = 1;
    for (const auto& item : finance.getTransactions())
        nextId = std::max(nextId, item.getId() + 1);

    const auto type = typeInput->currentIndex() == 0
        ? TransactionType::Income : TransactionType::Expense;
    const QString date = QDate::currentDate().toString(Qt::ISODate);

    FinanceManager updatedFinance = finance;
    if (!updatedFinance.addTransaction(Transaction(
            nextId, type, amount, category.toStdString(), date.toStdString()))) {
        QMessageBox::warning(this, "Transaction rejected",
            "The transaction is invalid or its ID already exists.");
        return;
    }

    if (!updatedFinance.saveToCSV(TRANSACTIONS_FILE)) {
        QMessageBox::critical(this, "Save failed",
            "The transaction could not be saved. Your current records were not changed.");
        return;
    }

    finance = updatedFinance;
    categoryInput->clear();
    amountInput->setValue(0.01);
    refreshTransactions();
    refreshSummary();
}

void FinanceWindow::refreshTransactions() {
    const auto& items = finance.getTransactions();
    transactionTable->setRowCount(static_cast<int>(items.size()));

    for (int row = 0; row < static_cast<int>(items.size()); ++row) {
        const auto& item = items[static_cast<size_t>(row)];
        transactionTable->setItem(row, 0, new QTableWidgetItem(QString::number(item.getId())));
        transactionTable->setItem(row, 1, new QTableWidgetItem(
            item.getType() == TransactionType::Income ? "Income" : "Expense"));
        transactionTable->setItem(row, 2, new QTableWidgetItem(QString::number(item.getAmount(), 'f', 2)));
        transactionTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(item.getCategory())));
        transactionTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(item.getDate())));
    }
    refreshSummary();
}

void FinanceWindow::refreshSummary() {
    const double income = finance.calculateIncome();
    const double expenses = finance.calculateExpenses();
    const double profit = finance.calculateNetProfit();

    incomeLabel->setText(QString("Total Income: $%1").arg(income, 0, 'f', 2));
    expensesLabel->setText(QString("Total Expenses: $%1").arg(expenses, 0, 'f', 2));
    profitLabel->setText(profit >= 0
        ? QString("Net Profit: $%1").arg(profit, 0, 'f', 2)
        : QString("Net Loss: $%1").arg(-profit, 0, 'f', 2));
}

void FinanceWindow::addAllocationCategory() {
    auto* row = new QWidget(this);
    auto* layout = new QHBoxLayout(row);
    auto* name = new QLineEdit(row);
    name->setPlaceholderText("Category name");
    auto* percentage = new QDoubleSpinBox(row);
    percentage->setRange(0.0, 100.0);
    percentage->setDecimals(2);
    percentage->setSuffix("%");
    auto* remove = new QPushButton("Remove", row);
    layout->addWidget(name);
    layout->addWidget(percentage);
    layout->addWidget(remove);
    categoryLayout->addWidget(row);
    connect(remove, &QPushButton::clicked, this, [this, row] {
        categoryLayout->removeWidget(row);
        row->deleteLater();
    });
}

void FinanceWindow::calculateAllocation() {
    AllocationManager allocation;
    QSet<QString> names;

    for (int i = 0; i < categoryLayout->count(); ++i) {
        auto* row = categoryLayout->itemAt(i)->widget();
        if (!row) continue;
        auto* name = row->findChild<QLineEdit*>();
        auto* percentage = row->findChild<QDoubleSpinBox*>();
        if (!name || !percentage) continue;

        const QString category = name->text().trimmed();
        const QString key = category.toCaseFolded();
        if (category.isEmpty() || names.contains(key)) {
            QMessageBox::warning(this, "Invalid categories",
                "Enter a unique, non-empty name for every allocation category.");
            return;
        }
        names.insert(key);
        if (!allocation.setPercentage(category.toStdString(), percentage->value())) {
            QMessageBox::warning(this, "Invalid percentage", "Each percentage must be between 0 and 100.");
            return;
        }
    }

    if (!allocation.validatePercentages()) {
        QMessageBox::warning(this, "Invalid allocation",
            "Allocation percentages must add up to exactly 100%.");
        return;
    }

    const double profit = finance.calculateNetProfit();
    if (profit <= 0.0) {
        resultLabel->setText("There is no positive net profit available to allocate.");
        return;
    }

    const auto amounts = allocation.allocate(profit);
    QString output = "Allocation Results\n";
    for (const auto& item : amounts) {
        output += QString("%1: $%2\n")
            .arg(QString::fromStdString(item.first))
            .arg(item.second, 0, 'f', 2);
    }
    resultLabel->setText(output);
}
