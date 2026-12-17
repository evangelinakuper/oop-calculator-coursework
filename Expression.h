#pragma once

#include <string>
#include <vector>

class Expression {
public:
    explicit Expression(std::string text);

    double evaluate(double left, double right) const;
    static double evaluateNumeric(std::string text);

private:
    enum class Variables { Allowed, Forbidden };
    enum class Code {
        LeftOperand, RightOperand, Constant, Negate,
        Add, Subtract, Multiply, Divide, Power
    };

    struct Instruction {
        Code code;
        double value = 0.0;
    };

    class Parser;
    Expression(std::string text, Variables variables);
    static double calculateBinary(Code code, double left, double right);

    std::vector<Instruction> instructions_;
};
