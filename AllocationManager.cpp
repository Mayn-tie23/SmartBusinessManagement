#include "AllocationManager.h"

#include <cmath>

bool AllocationManager::setPercentage(
    const std::string& category,
    double percentage
) {
    if (category.empty() ||
        !std::isfinite(percentage) ||
        percentage < 0 ||
        percentage > 100) {
        return false;
    }

    percentages[category] = percentage;
    return true;
}

bool AllocationManager::validatePercentages() const {
    if (percentages.empty()) {
        return false;
    }

    double total = 0.0;

    for (const auto& entry : percentages) {
        total += entry.second;
    }

    return std::abs(total - 100.0) < 0.000001;
}

std::map<std::string, double> AllocationManager::allocate(
    double netProfit
) const {
    if (!std::isfinite(netProfit) ||
        netProfit < 0 ||
        !validatePercentages()) {
        return {};
    }

    std::map<std::string, double> result;

    for (const auto& entry : percentages) {
        result[entry.first] = netProfit * entry.second / 100.0;
    }

    return result;
}

const std::map<std::string, double>&
AllocationManager::getPercentages() const {
    return percentages;
}