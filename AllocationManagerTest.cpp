#include "AllocationManager.h"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    AllocationManager manager;

    // Set allocation percentages
    assert(manager.setPercentage("Savings", 40));
    assert(manager.setPercentage("Operations", 35));
    assert(manager.setPercentage("Marketing", 25));

    // Check that percentages total 100%
    assert(manager.validatePercentages());

    // Allocate net profit of 1000
    auto result = manager.allocate(1000);

    assert(result.size() == 3);
    assert(std::abs(result["Savings"] - 400) < 0.000001);
    assert(std::abs(result["Operations"] - 350) < 0.000001);
    assert(std::abs(result["Marketing"] - 250) < 0.000001);

    // Check invalid percentages
    assert(!manager.setPercentage("Invalid", 150));

    // Check that an incomplete allocation is rejected
    AllocationManager invalidManager;
    invalidManager.setPercentage("Savings", 50);

    assert(!invalidManager.validatePercentages());
    assert(invalidManager.allocate(1000).empty());

    // Check negative profit is rejected
    assert(manager.allocate(-100).empty());

    std::cout << "All AllocationManager tests passed!" << std::endl;

    return 0;
}