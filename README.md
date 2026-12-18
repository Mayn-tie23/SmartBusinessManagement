# Smart Business Management System

A C++17 business-management application for small and medium-sized businesses. The project brings together inventory, sales, financial transaction tracking, CSV persistence and business reports.

## Project capabilities

### Backend
- Manage products and stock quantities.
- Record sales and calculate sale totals and revenue.
- Update stock when a sale is accepted.
- Record income and expenses and calculate net profit or loss.
- Allocate positive net profit by user-defined percentages.
- Read and write business records in CSV format.

### Optional Qt desktop interface
When Qt 6 Widgets and Qt 6 Charts are installed, CMake can also build `SmartBusinessManagementGUI`. The desktop interface includes Inventory, Sales, Finance and Reports windows.

The command-line/backend executable and automated tests do not require Qt. If Qt is not found, CMake prints a message and skips only the GUI target.

## Requirements

- CMake 3.16 or newer
- A C++17 compiler (Visual Studio 2022, Apple Clang or GCC)
- Qt 6 Widgets and Charts only when building the GUI

## Build the backend

Run these commands from the repository root:

```bash
cmake -S . -B build -DBUILD_GUI=OFF
cmake --build build --config Release
```

On macOS/Linux, run the application with:

```bash
./build/SmartBusinessManagement
```

On Windows with a multi-configuration generator, the executable is usually under `build/Release/`.

## Run automated tests

```bash
ctest --test-dir build --output-on-failure
```

Seven CTest targets are currently configured:

1. `SaleTest`
2. `InventoryManagerTest`
3. `SalesInventoryTest`
4. `CSVStorageTest`
5. `SalesManagerCSVTest`
6. `FinanceManagerTest`
7. `AllocationManagerTest`

A test target being configured does not by itself prove that it passes. Run the commands above and check that CTest reports all tests passing.

## Build the Qt desktop interface

Install Qt 6 with the Widgets and Charts modules and ensure that CMake can locate the Qt installation. Then run:

```bash
cmake -S . -B build-gui -DBUILD_GUI=ON -DCMAKE_PREFIX_PATH="/path/to/Qt/6.x.x/<compiler>"
cmake --build build-gui --config Release
```

The GUI executable is named `SmartBusinessManagementGUI`. If Qt is not installed or cannot be located, the backend remains buildable; the GUI target is skipped.

## CSV data files

The application reads and writes CSV files in its current working directory. The GUI/backend modules use:

- `inventory.csv` — product records and stock.
- `sales.csv` — recorded sales.
- `transactions.csv` — income and expense records.

Run the program from the directory where you want these data files stored. Keep backups of business data before manual edits.

## Known scope and limitations

- The reports currently summarize sales and inventory by product; they should not be described as monthly trend analysis.
- The current allocation feature distributes positive net profit. It rejects invalid percentage sets and non-positive profit.
- GUI availability depends on the Qt 6 installation and has to be verified on the target submission computer.
- This project uses CSV persistence rather than a database.

## Repository structure

The repository keeps the C++ source and test files at the root, with design and project notes in `docs/`. Generated build output belongs in `build/` or another ignored build directory.
