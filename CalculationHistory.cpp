#include "CalculationHistory.h"

#include <utility>

void CalculationHistory::add(Calculation calculation) {
    entries_.push_back(std::move(calculation));
}

const std::vector<Calculation>& CalculationHistory::entries() const {
    return entries_;
}
