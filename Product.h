#pragma once

#include <string>
#include <vector>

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
    const std::string& filename
);

std::vector<Product> loadInventoryFromCSV(const std::string& filename);