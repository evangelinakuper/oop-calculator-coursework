#include "FormulaOperation.h"

#include <utility>

FormulaOperation::FormulaOperation(std::string formula)
    : name_("формула " + formula), expression_(std::move(formula)) {}

const char* FormulaOperation::name() const {
    return name_.c_str();
}

double FormulaOperation::calculate(double left, double right) const {
    return expression_.evaluate(left, right);
}
