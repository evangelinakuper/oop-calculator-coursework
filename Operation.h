#pragma once

class Operation {
public:
    virtual ~Operation() = default;
    virtual const char* name() const = 0;
    virtual double calculate(double left, double right) const = 0;
};
