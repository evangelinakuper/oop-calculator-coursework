#pragma once

#include "CalculationHistory.h"
#include "OperationRegistry.h"

#include <string>

class Calculator {
public:
    explicit Calculator(OperationRegistry operations);

    void addFormula(char symbol, std::string formula);
    void editFormula(char symbol, std::string formula);
    const Operation* findEditableOperation(char symbol) const;

    double calculate(char symbol, double left, double right);
    double calculateExpression(const std::string& expression);
    const OperationRegistry& operations() const;
    const CalculationHistory& history() const;

private:
    OperationRegistry operations_;
    CalculationHistory history_;
};
