#include "Multiplication.h"

const char* Multiplication::name() const {
    return "умножение";
}

double Multiplication::calculate(double left, double right) const {
    return left * right;
}
