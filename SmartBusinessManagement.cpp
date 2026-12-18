#include "InventoryManager.h"
#include <iostream>

int main() {
    InventoryManager inventory;
    if (!inventory.loadFromCSV("inventory.csv")) {
        std::cerr << "Warning: inventory.csv could not be loaded. Starting with an empty inventory.\n";
    }

    std::cout << "\n--- SMART BUSINESS MANAGEMENT SYSTEM ---\n";
    std::cout << "\nCURRENT INVENTORY\n";
    if (inventory.getProducts().empty()) {
        std::cout << "No products available. Add products through the Qt GUI or your inventory CSV file.\n";
    } else {
        for (const auto& product : inventory.getProducts()) {
            std::cout << "ID: " << product.getId()
                      << " | Name: " << product.getName()
                      << " | Price: $" << product.getPrice()
                      << " | Quantity: " << product.getQuantity()
                      << '\n';
        }
    }
    std::cout << "\nBackend startup check completed.\n";
    return 0;
}
