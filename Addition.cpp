#include "Addition.h"

const char* Addition::name() const {
    return "сложение";
}

double Addition::calculate(double left, double right) const {
    return left + right;
}
