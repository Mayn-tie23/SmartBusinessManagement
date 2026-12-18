# Smart Business Management System — Architecture

## 1. System overview

The application is a C++17 system with a backend layer for inventory, sales, finance, allocation and CSV persistence. An optional Qt 6 desktop interface provides screens for common workflows and reports.

The backend is intentionally buildable and testable without Qt. When Qt 6 Widgets and Charts are available, CMake adds the separate `SmartBusinessManagementGUI` target.

## 2. Implemented modules

| Module | Main types | Responsibility |
|---|---|---|
| Inventory | `Product`, `InventoryManager` | Product details, stock changes, inventory CSV |
| Sales | `Sale`, `SalesManager` | Validate and record sales, calculate revenue, update stock |
| Finance | `Transaction`, `FinanceManager` | Track income/expenses, calculate totals and net profit |
| Allocation | `AllocationManager` | Validate percentage totals and distribute positive net profit |
| Storage | `CSVStorage` | Read and write CSV rows |
| Desktop UI (optional) | `MainWindow`, `InventoryWindow`, `SalesWindow`, `FinanceWindow`, `ReportsWindow` | Qt-based user interface |

## 3. Main dependencies and data flow

1. InventoryManager owns the in-memory product collection and uses the inventory CSV loading and saving functions for persistence.
2. SalesManager uses InventoryManager to check product availability and update stock when recording a sale.
3. FinanceManager stores income and expense transactions and calculates income, expenses and net profit.
4. AllocationManager accepts category percentages and returns allocated amounts when the configured percentages total 100% and the amount is valid.
5. The optional Qt windows call the backend managers and display the resulting data.

## 4. Persistence

CSV files are stored relative to the application's current working directory:

| File | Data |
|---|---|
| `inventory.csv` | Product ID, name, price and quantity |
| `sales.csv` | Sale ID, product ID, quantity, unit price and date |
| `transactions.csv` | Transaction ID, type, amount, category and date |

CSV files are human-readable and suitable for the scope of this academic project. They are not a substitute for a transactional database in a multi-user production system.

## 5. Build configuration

CMake defines a backend executable and seven test executables. The GUI build is controlled by `BUILD_GUI` (default: `ON`). CMake searches quietly for Qt 6 Widgets and Charts. If those components are not available, it reports that the GUI target is skipped while leaving the backend and tests available.

## 6. Testing

The CTest suite contains tests for sales, inventory, sales/inventory integration, CSV storage, sales CSV persistence, finance and allocation. Execute:

```bash
cmake -S . -B build -DBUILD_GUI=OFF
cmake --build build
ctest --test-dir build --output-on-failure
```

Only report test success after running the suite and confirming the CTest summary.

## 7. Scope notes

The current repository contains no separate Analytics or PerformanceAnalyzer backend class. Reports are implemented in the optional Qt ReportsWindow. The reports currently group sales units and revenue by product and show remaining stock by product. The architecture therefore does not claim monthly trend analysis, MVC implementation, Factory pattern, Observer pattern or generic repository/report templates.
