#include "InventoryManager.h"
#include <iostream>
#include <cassert>
#include <cstdio>

int main() {
    InventoryManager inventory;

    Product rice(101, "Rice", 15.0, 20);
    Product sugar(102, "Sugar", 10.0, 30);

    assert(inventory.addProduct(rice));
    assert(inventory.addProduct(sugar));
    assert(!inventory.addProduct(rice));

    Product* found = inventory.findProduct(101);
    assert(found != nullptr);
    assert(found->getName() == "Rice");

    assert(inventory.updateStock(101, 15));
    assert(inventory.findProduct(101)->getQuantity() == 15);

    assert(inventory.removeProduct(102));
    assert(inventory.findProduct(102) == nullptr);
    assert(inventory.getProducts().size() == 1);

    // Test saving inventory to CSV
    assert(inventory.saveToCSV("test_inventory.csv"));

    // Test loading inventory from CSV
    InventoryManager loadedInventory;
    assert(loadedInventory.loadFromCSV("test_inventory.csv"));

    assert(loadedInventory.getProducts().size() == 1);
    assert(loadedInventory.findProduct(101) != nullptr);
    assert(loadedInventory.findProduct(101)->getName() == "Rice");
    assert(loadedInventory.findProduct(101)->getPrice() == 15.0);
    assert(loadedInventory.findProduct(101)->getQuantity() == 15);

    // Test missing CSV file
    InventoryManager emptyInventory;
    assert(emptyInventory.loadFromCSV("missing_inventory.csv"));
    assert(emptyInventory.getProducts().empty());

    std::remove("test_inventory.csv");

    std::cout << "Inventory tests passed.\n";
    std::cout << "CSV saving and loading tests passed.\n";
    std::cout << "Missing file handling test passed.\n";

    return 0;
}