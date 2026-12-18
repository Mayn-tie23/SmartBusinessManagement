
# Smart Business Management System
## Implemented Class Interfaces

## 1. Overview

This document describes the implemented C++17 interfaces for the Inventory, Sales, Finance, Allocation, CSV Storage and optional Qt GUI modules.

The interfaces below reflect the current project header files.

## 2. Inventory Module

### Product.h

Stores product information and manages stock.

```cpp
class Product {
private:
    int id;
    std::string name;
    double price;
    int quantity;

public:
    Product(int id, std::string name, double price, int quantity);
    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getQuantity() const;
    void addStock(int amount);
    bool removeStock(int amount);
    bool isLowStock() const;
};

bool saveInventoryToCSV(
    const std::vector<Product>& inventory,
    const std::string& filename);

std::vector<Product> loadInventoryFromCSV(
    const std::string& filename);
```

### InventoryManager.h

Manages the in-memory product collection and inventory operations.

```cpp
class InventoryManager {
private:
    std::vector<Product> products;

public:
    bool addProduct(const Product& product);
    bool removeProduct(int id);
    bool updateStock(int id, int quantity);
    Product* findProduct(int id);
    const std::vector<Product>& getProducts() const;
    bool saveToCSV(const std::string& filename) const;
    bool loadFromCSV(const std::string& filename);
};
```

## 3. Sales Module

### Sale.h

Represents an individual sale.

```cpp
class Sale {
private:
    int saleId;
    int productId;
    int quantity;
    double unitPrice;
    std::string date;

public:
    Sale(int saleId, int productId, int quantity,
         double unitPrice, std::string date);
    int getSaleId() const;
    int getProductId() const;
    int getQuantity() const;
    double getUnitPrice() const;
    std::string getDate() const;
    double getTotal() const;
};
```

### SalesManager.h

Records sales, checks inventory and manages sales records.

```cpp
class SalesManager {
private:
    std::vector<Sale> sales;
    InventoryManager& inventory;

public:
    explicit SalesManager(InventoryManager& inventory);
    bool recordSale(const Sale& sale);
    double calculateRevenue() const;
    const std::vector<Sale>& getSales() const;
    bool saveToCSV(const std::string& filename) const;
    bool loadFromCSV(const std::string& filename);
};
```

## 4. Finance Module

### Transaction.h

Represents an income or expense transaction.

```cpp
enum class TransactionType {
    Income,
    Expense
};

class Transaction {
private:
    int id;
    TransactionType type;
    double amount;
    std::string category;
    std::string date;

public:
    Transaction(int id, TransactionType type,
                double amount, std::string category,
                std::string date);
    int getId() const;
    TransactionType getType() const;
    double getAmount() const;
    std::string getCategory() const;
    std::string getDate() const;
};
```

### FinanceManager.h

Stores financial transactions and calculates financial totals.

```cpp
class FinanceManager {
private:
    std::vector<Transaction> transactions;

public:
    bool addTransaction(const Transaction& transaction);
    double calculateIncome() const;
    double calculateExpenses() const;
    double calculateNetProfit() const;
    const std::vector<Transaction>& getTransactions() const;
    bool saveToCSV(const std::string& filename) const;
    bool loadFromCSV(const std::string& filename);
};
```

### AllocationManager.h

Validates category percentages and calculates allocation amounts.

```cpp
class AllocationManager {
private:
    std::map<std::string, double> percentages;

public:
    bool setPercentage(const std::string& category, double percentage);
    bool validatePercentages() const;
    std::map<std::string, double> allocate(double netProfit) const;
    const std::map<std::string, double>& getPercentages() const;
};
```

## 5. CSV Storage Module

### CSVStorage.h

Provides shared functions for reading and writing CSV rows.

```cpp
class CSVStorage {
public:
    static bool writeRows(
        const std::string& filename,
        const std::vector<std::vector<std::string>>& rows);

    static std::vector<std::vector<std::string>>
        readRows(const std::string& filename);
};
```

Inventory also has its own CSV loading and saving functions declared in `Product.h`.

## 6. GUI Module

The optional desktop interface uses Qt 6 Widgets and Charts.

### MainWindow.h

Provides the main application window and navigation to the other windows.

```cpp
class MainWindow : public QMainWindow {
public:
    explicit MainWindow(bool outputMode = false,
                        QWidget* parent = nullptr);

private:
    bool outputMode;
    QPushButton* inventoryButton{};
    QPushButton* salesButton{};
    QPushButton* financeButton{};
    QPushButton* reportsButton{};

    void openInventory();
    void openSales();
    void openFinance();
    void openReports();
};
```

### InventoryWindow.h

Provides inventory management controls and displays products.

```cpp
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
```

### SalesWindow.h

Provides sales operations and sales history.

```cpp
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
```

### FinanceWindow.h

Provides transaction entry, financial summaries and allocation controls.

```cpp
class FinanceWindow : public QWidget {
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
```

### ReportsWindow.h

Displays sales, revenue and inventory charts.

```cpp
class ReportsWindow : public QWidget {
public:
    explicit ReportsWindow(QWidget* parent = nullptr);

private:
    QVBoxLayout* mainLayout{};

    void showSalesChart();
    void showRevenueChart();
    void showInventoryChart();

    void addLineChart(
        const QString& title,
        const QString& seriesName,
        const QStringList& categories,
        const QList<double>& values,
        bool wholeNumbers = false);
};
```

## 7. Module Dependencies

| Module | Main dependencies |
|---|---|
| Inventory | Product |
| Sales | Sale, InventoryManager |
| Finance | Transaction |
| Allocation | Category percentages and financial values |
| CSV Storage | String and vector data |
| GUI | Qt 6 and relevant business modules |

## 8. Integration and Testing

- The project uses C++17.
- Business logic is implemented separately from the Qt interface.
- Inventory and sales operations validate product availability and stock.
- FinanceManager records income and expense transactions.
- AllocationManager validates percentage totals before calculating distributions.
- CSV functions provide local data persistence.
- The backend is tested independently of Qt.
- Seven automated backend test targets are configured in CMake.

The project does not currently implement a separate PerformanceAnalyzer class or a dedicated monthly analytics module.
