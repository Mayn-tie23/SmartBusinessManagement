cmake_minimum_required(VERSION 3.16)
project(SmartBusinessManagement LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

set(BACKEND_SOURCES
    Product.cpp
    Sale.cpp
    InventoryManager.cpp
    SalesManager.cpp
    CSVStorage.cpp
    Transaction.cpp
    FinanceManager.cpp
    AllocationManager.cpp
)

add_executable(SmartBusinessManagement
    SmartBusinessManagement.cpp
    ${BACKEND_SOURCES}
)

if(BUILD_TESTING)
    add_executable(SaleTest Sale.cpp SaleTest.cpp)
    add_test(NAME SaleTest COMMAND SaleTest)

    add_executable(InventoryManagerTest Product.cpp InventoryManager.cpp InventoryManagerTest.cpp)
    add_test(NAME InventoryManagerTest COMMAND InventoryManagerTest)

    add_executable(SalesInventoryTest
        Product.cpp Sale.cpp InventoryManager.cpp SalesManager.cpp CSVStorage.cpp
        SalesInventoryTest.cpp
    )
    add_test(NAME SalesInventoryTest COMMAND SalesInventoryTest)

    add_executable(CSVStorageTest CSVStorage.cpp CSVStorageTest.cpp)
    add_test(NAME CSVStorageTest COMMAND CSVStorageTest)

    add_executable(SalesManagerCSVTest
        Product.cpp Sale.cpp InventoryManager.cpp SalesManager.cpp CSVStorage.cpp
        SalesManagerCSVTest.cpp
    )
    add_test(NAME SalesManagerCSVTest COMMAND SalesManagerCSVTest)

    add_executable(FinanceManagerTest
        Transaction.cpp FinanceManager.cpp CSVStorage.cpp FinanceManagerTest.cpp
    )
    add_test(NAME FinanceManagerTest COMMAND FinanceManagerTest)

    add_executable(AllocationManagerTest AllocationManager.cpp AllocationManagerTest.cpp)
    add_test(NAME AllocationManagerTest COMMAND AllocationManagerTest)
endif()

option(BUILD_GUI "Build the Qt desktop interface when Qt 6 is available" ON)
if(BUILD_GUI)
    find_package(Qt6 QUIET COMPONENTS Widgets Charts)
    if(Qt6_FOUND)
        add_executable(SmartBusinessManagementGUI
            MainGUI.cpp
            MainWindow.cpp
            InventoryWindow.cpp
            SalesWindow.cpp
            FinanceWindow.cpp
            ReportsWindow.cpp
            ${BACKEND_SOURCES}
        )
        target_link_libraries(SmartBusinessManagementGUI PRIVATE Qt6::Widgets Qt6::Charts)
        target_include_directories(SmartBusinessManagementGUI PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
        set_target_properties(SmartBusinessManagementGUI PROPERTIES AUTOMOC ON)
    else()
        message(STATUS "Qt 6 Widgets/Charts not found; GUI target will be skipped. Backend and tests remain available.")
    endif()
endif()
