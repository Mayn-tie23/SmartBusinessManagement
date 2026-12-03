
#pragma once

#include "Product.h"
#include <vector>

class SalesManager {
public:
    static bool sell(std::vector<Product>& products,
        int id, int quantity, double& total) {
        if (quantity <= 0)
            return false;

        for (auto& product : products) {
            if (product.getId() == id) {
                if (quantity > product.getQuantity())
                    return false;

                total = product.getPrice() * quantity;
                return product.removeStock(quantity);
            }
        }

        return false;
    }
};
