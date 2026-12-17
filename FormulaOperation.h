#pragma once

#include "Expression.h"
#include "Operation.h"

#include <string>

class FormulaOperation final : public Operation {
public:
    explicit FormulaOperation(std::string formula);

    const char* name() const override;
    double calculate(double left, double right) const override;

private:
    std::string name_;
    Expression expression_;
};
