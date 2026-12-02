#include <iostream>
#include "InventoryManager.h"

int main() {
    InventoryManager inventory;

    // Load saved inventory when the application starts
    inventory.loadFromCSV("inventory.csv");
    inventory.addProduct(Product(101, "Rice", 15.0, 20));

    std::cout << "\n--- SMART BUSINESS MANAGEMENT SYSTEM ---\n";
    std::cout << "\nCURRENT INVENTORY\n";

    if (inventory.getProducts().empty()) {
        std::cout << "No products available.\n";
    } else {
        for (const auto& product : inventory.getProducts()) {
            std::cout << "ID: " << product.getId()
                      << " | Name: " << product.getName()
                      << " | Price: $" << product.getPrice()
                      << " | Quantity: " << product.getQuantity()
                      << '\n';
        }
    }

    // Save inventory before exiting
    if (inventory.saveToCSV("inventory.csv")) {
        std::cout << "\nInventory saved successfully.\n";
    } else {
        std::cout << "\nError saving inventory.\n";
        return 1;
    }

    return 0;
}