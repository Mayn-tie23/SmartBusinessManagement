#include "Product.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cmath>

Product::Product(int id, std::string name, double price, int quantity)
    : id(id), name(name), price(price), quantity(quantity) {}

int Product::getId() const { return id; }
std::string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getQuantity() const { return quantity; }

void Product::addStock(int amount) {
    if (amount > 0) {
        quantity += amount;
    }
}

bool Product::removeStock(int amount) {
    if (amount > 0 && quantity >= amount) {
        quantity -= amount;
        return true;
    }
    return false;
}

bool Product::isLowStock() const {
    return quantity <= 5;
}

bool saveInventoryToCSV(
    const std::vector<Product>& inventory,
    const std::string& filename
) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing.\n";
        return false;
    }

    file << "ID,Name,Price,Quantity\n";

    for (const auto& product : inventory) {
        std::string name = product.getName();
        std::string escapedName = "\"";

        for (char c : name) {
            if (c == '"') {
                escapedName += "\"\"";
            } else {
                escapedName += c;
            }
        }

        escapedName += "\"";

        file << product.getId() << ","
             << escapedName << ","
             << product.getPrice() << ","
             << product.getQuantity() << "\n";
    }

    file.close();

    if (!file.good()) {
        std::cerr << "Error: Failed to save inventory.\n";
        return false;
    }

    std::cout << "Inventory saved to " << filename << "\n";
    return true;
}

std::vector<Product> loadInventoryFromCSV(const std::string& filename) {
    std::vector<Product> inventory;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cout << "No inventory file found. Starting fresh.\n";
        return inventory;
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        try {
            std::stringstream ss(line);
            std::string idStr, name, priceStr, qtyStr;

            std::getline(ss, idStr, ',');

            if (ss.peek() == '"') {
                ss.get();
                bool closed = false;

                while (ss.good()) {
                    char c = ss.get();

                    if (c == '"') {
                        if (ss.peek() == '"') {
                            ss.get();
                            name += '"';
                        } else {
                            closed = true;
                            break;
                        }
                    } else {
                        name += c;
                    }
                }

                if (!closed || ss.get() != ',') {
                    continue;
                }
            } else {
                std::getline(ss, name, ',');
            }

            std::getline(ss, priceStr, ',');
            std::getline(ss, qtyStr);

            int id = std::stoi(idStr);
            double price = std::stod(priceStr);
            int quantity = std::stoi(qtyStr);

            if (id <= 0 || price < 0 || !std::isfinite(price) || quantity < 0) {
                continue;
            }

            inventory.emplace_back(id, name, price, quantity);
        } catch (const std::exception&) {
            std::cerr << "Skipping invalid CSV row: " << line << "\n";
        }
    }

    std::cout << "Loaded " << inventory.size()
              << " products from " << filename << "\n";

    return inventory;
}