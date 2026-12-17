#include "Division.h"

#include <stdexcept>

const char* Division::name() const {
    return "деление";
}

double Division::calculate(double left, double right) const {
    if (right == 0.0) {
        throw std::runtime_error("делить на ноль нельзя");
    }
    return left / right;
}
