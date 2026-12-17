#include "Expression.h"

#include "Division.h"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cmath>
#include <stdexcept>
#include <utility>

// Преобразует выражение в последовательность команд для стекового вычисления.
class Expression::Parser {
public:
    Parser(std::string text, Variables variables)
        : text_(std::move(text)), variables_(variables) {
        std::replace(text_.begin(), text_.end(), ',', '.');
    }

    std::vector<Instruction> parse() {
        if (text_.size() > 512) {
            throw std::invalid_argument("выражение слишком длинное (максимум 512 символов)");
        }

        parseSum();
        peek();
        if (position_ != text_.size()) {
            throw std::invalid_argument("лишние символы в конце выражения");
        }
        return std::move(instructions_);
    }

private:
    char peek() {
        while (position_ < text_.size() &&
               std::isspace(static_cast<unsigned char>(text_[position_]))) {
            ++position_;
        }
        return position_ == text_.size() ? '\0' : text_[position_];
    }

    bool consume(char token) {
        if (peek() != token) {
            return false;
        }
        ++position_;
        return true;
    }

    void parseSum() {
        parseProduct();
        for (char token = peek(); token == '+' || token == '-'; token = peek()) {
            ++position_;
            parseProduct();
            instructions_.push_back({token == '+' ? Code::Add : Code::Subtract});
        }
    }

    void parseProduct() {
        parseUnary();
        for (char token = peek(); token == '*' || token == '/'; token = peek()) {
            ++position_;
            parseUnary();
            instructions_.push_back({token == '*' ? Code::Multiply : Code::Divide});
        }
    }

    void parseUnary() {
        if (consume('-')) {
            parseUnary();
            instructions_.push_back({Code::Negate});
        } else if (consume('+')) {
            parseUnary();
        } else {
            parsePower();
        }
    }

    void parsePower() {
        parseOperand();
        if (consume('^')) {
            parseUnary();
            instructions_.push_back({Code::Power});
        }
    }

    void parseOperand() {
        const char token = peek();
        if (token == 'a' || token == 'b') {
            if (variables_ == Variables::Forbidden) {
                throw std::invalid_argument("используйте числа вместо переменных a и b");
            }
            ++position_;
            instructions_.push_back({token == 'a' ? Code::LeftOperand : Code::RightOperand});
        } else if (consume('(')) {
            parseSum();
            if (!consume(')')) {
                throw std::invalid_argument("пропущена закрывающая скобка");
            }
        } else {
            parseConstant();
        }
    }

    void parseConstant() {
        const char* start = text_.data();
        double value = 0.0;
        const auto result = std::from_chars(start + position_, start + text_.size(), value);
        if (result.ec == std::errc::result_out_of_range) {
            throw std::invalid_argument("число вне допустимого диапазона");
        }
        if (result.ec != std::errc{} || !std::isfinite(value)) {
            throw std::invalid_argument(variables_ == Variables::Allowed
                ? "ожидалось число, a, b или скобка"
                : "ожидалось число или открывающая скобка");
        }
        position_ = static_cast<std::size_t>(result.ptr - start);
        instructions_.push_back({Code::Constant, value});
    }

    std::string text_;
    Variables variables_;
    std::size_t position_ = 0;
    std::vector<Instruction> instructions_;
};

Expression::Expression(std::string text)
    : Expression(std::move(text), Variables::Allowed) {}

Expression::Expression(std::string text, Variables variables)
    : instructions_(Parser(std::move(text), variables).parse()) {}

double Expression::evaluateNumeric(std::string text) {
    return Expression(std::move(text), Variables::Forbidden).evaluate(0.0, 0.0);
}

double Expression::evaluate(double left, double right) const {
    std::vector<double> stack;
    stack.reserve(instructions_.size());

    for (const auto& instruction : instructions_) {
        switch (instruction.code) {
        case Code::LeftOperand:
            stack.push_back(left);
            break;
        case Code::RightOperand:
            stack.push_back(right);
            break;
        case Code::Constant:
            stack.push_back(instruction.value);
            break;
        case Code::Negate:
            stack.back() = -stack.back();
            break;
        default: {
            const double rightOperand = stack.back();
            stack.pop_back();
            const double result = calculateBinary(instruction.code, stack.back(), rightOperand);
            if (std::isnan(result)) {
                throw std::runtime_error("выражение не определено для этих чисел");
            }
            if (!std::isfinite(result)) {
                throw std::runtime_error("результат вне диапазона чисел");
            }
            stack.back() = result;
            break;
        }
        }
    }
    return stack.back();
}

double Expression::calculateBinary(Code code, double left, double right) {
    switch (code) {
    case Code::Add:
        return left + right;
    case Code::Subtract:
        return left - right;
    case Code::Multiply:
        return left * right;
    case Code::Divide:
        return Division{}.calculate(left, right);
    case Code::Power:
        return std::pow(left, right);
    default:
        throw std::logic_error("ожидалась бинарная операция");
    }
}
