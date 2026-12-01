#pragma once

#include <map>
#include <string>

class AllocationManager {
private:
    std::map<std::string, double> percentages;

public:
    bool setPercentage(const std::string& category, double percentage);

    bool validatePercentages() const;

    std::map<std::string, double> allocate(double netProfit) const;

    const std::map<std::string, double>& getPercentages() const;
};