#pragma once

#include <string>
#include <vector>

struct Calculation {
    std::string expression;
    double result;
};

class CalculationHistory {
public:
    void add(Calculation calculation);
    const std::vector<Calculation>& entries() const;

private:
    std::vector<Calculation> entries_;
};
