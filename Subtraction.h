#pragma once

#include "Operation.h"

class Subtraction final : public Operation {
public:
    const char* name() const override;
    double calculate(double left, double right) const override;
};
