# Smart Business Management System

## 1. Project description

Smart Business Management System is a C++17 application intended to help small and medium-sized businesses maintain basic inventory, sales and financial records in one place.

The system provides a backend that can be built without a graphical toolkit. An optional Qt 6 interface adds windows for inventory, sales, finance and reports.

## 2. Objectives

- Keep product and stock information organized.
- Record sales and calculate transaction totals.
- Update stock when sales are recorded.
- Record income and expenses and calculate net profit or loss.
- Allow positive net profit to be distributed across user-defined categories.
- Save and reload records using CSV files.
- Provide a desktop interface and simple business summaries when Qt 6 is available.

## 3. Functional requirements and implementation status

| Requirement | Current implementation |
|---|---|
| Add, remove and update products | Implemented in InventoryManager and GUI inventory window |
| Save and load inventory | Implemented using inventory-specific CSV loading and saving functions |
| Record sales and calculate totals | Implemented in SalesManager |
| Reduce stock after a sale | Implemented in SalesManager |
| Save and load sales | Implemented with CSV storage |
| Record income and expenses | Implemented in FinanceManager and optional GUI |
| Calculate income, expenses and net profit/loss | Implemented in FinanceManager |
| Percentage-based allocation | Implemented for valid positive net profit |
| Business reports | Optional Qt reports grouped by product |
| Monthly comparison and trend analysis | Not implemented as a distinct analytics feature |
| Database-backed multi-user operation | Outside the current project scope |

## 4. Non-functional considerations

- C++17 is used for the application logic.
- CMake provides a cross-platform build configuration.
- Backend tests can be built without Qt.
- CSV files provide simple local persistence.
- Input validation is applied in the business logic and interface.
- The project is separated into focused classes to support maintenance and testing.

## 5. Technologies

- C++17
- CMake 3.16+
- Qt 6 Widgets and Charts (optional GUI)
- CSV file storage
- Git and GitHub

## 6. Build and test

See the root [README.md](../README.md) for backend build instructions, test commands and the optional Qt GUI build steps.
The project defines seven automated backend test targets. On the reviewed macOS build, all seven tests passed.

## 7. Expected demonstration

A submission demonstration should show:
1. Building the backend application.
2. Running the seven configured automated test targets.
3. Adding or loading products and showing current stock.
4. Recording a sale and showing the updated stock and sales history.
5. Recording income and expenses and showing net profit or loss.
6. Entering allocation percentages totalling 100% and calculating the distribution of positive net profit.
7. Opening reports in the Qt GUI when Qt is available.

## 8. Limitations

The project is a local desktop/console application using CSV files. It does not currently provide database transactions, concurrent multi-user access, authentication or a dedicated monthly analytics engine. The optional Qt GUI must be built and tested on the submission computer with compatible Qt modules installed.
