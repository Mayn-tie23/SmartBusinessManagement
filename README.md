# Smart Business Management System

A C++17 application for small and medium-sized businesses. It brings inventory, sales, financial records and business reports into one desktop application.

## Features

- Add, remove and update inventory products.
- Record sales while checking available stock.
- Save inventory and sales records to CSV files.
- Record income and expenses and calculate net profit or loss.
- Allocate positive net profit across user-defined categories whose percentages total 100%.
- View sales, revenue, inventory and financial summary charts.

## Technologies

- C++17
- CMake 3.16 or newer
- Qt 6 Widgets and Qt 6 Charts for the desktop interface
- CSV files for persistent data
- Visual Studio 2022 (Windows) or another supported C++17 compiler

## Build the backend and run tests

From the repository root:

```bash
cmake -S . -B build -DBUILD_GUI=OFF
cmake --build build
ctest --test-dir build --output-on-failure
```

The project contains seven backend test targets. A successful test run reports all seven tests as passed.

## Build the Qt desktop application

Install Qt 6 with the **Widgets** and **Charts** modules, plus a compatible C++17 compiler and CMake. If CMake cannot automatically find Qt, set `CMAKE_PREFIX_PATH` to the Qt installation directory.

Example using a Qt installation directory:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64"
cmake --build build --config Release
```

The GUI target is named `SmartBusinessManagementGUI`. If Qt 6 Widgets or Charts is not found, CMake skips the GUI target while keeping the backend and tests available.

## CSV data files

The application stores its data in the working directory:

- `inventory.csv` — product inventory.
- `sales.csv` — recorded sales.
- `transactions.csv` — income and expense transactions.

Keep these files together with the application data. Back them up before manually editing them.

## Notes

- Sales reduce the corresponding inventory quantity and create a sales income transaction.
- Finance allocation uses net profit only. A loss or zero profit cannot be allocated.
- The GUI uses the same backend managers and CSV formats as the command-line/backend tests.
