#include "Subtraction.h"

const char* Subtraction::name() const {
    return "вычитание";
}

double Subtraction::calculate(double left, double right) const {
    return left - right;
}
