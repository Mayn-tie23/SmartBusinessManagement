
#include "SalesManager.h"
#include <iostream>
#include <vector>

int main() {
    std::vector<Product> products = {
        Product(1, "Rice", 5.0, 10)
    };

    double total = 0;
    int passed = 0;
    int tests = 0;

    auto check = [&](bool result) {
        ++tests;
        if (result) ++passed;
        else std::cout << "Test " << tests << " FAILED\n";
        };

    check(SalesManager::sell(products, 1, 2, total));
    check(total == 10.0);
    check(products[0].getQuantity() == 8);

    check(!SalesManager::sell(products, 1, 20, total));
    check(products[0].getQuantity() == 8);

    check(!SalesManager::sell(products, 1, 0, total));
    check(!SalesManager::sell(products, 99, 1, total));

    std::cout << passed << "/" << tests
        << " tests passed\n";

    return passed == tests ? 0 : 1;
}
