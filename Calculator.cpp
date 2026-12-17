#include "Calculator.h"

#include "Expression.h"
#include "FormulaOperation.h"

#include <cmath>
#include <iomanip>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <utility>

Calculator::Calculator(OperationRegistry operations)
    : operations_(std::move(operations)) {}

void Calculator::addFormula(char symbol, std::string formula) {
    operations_.add(symbol, std::make_unique<FormulaOperation>(std::move(formula)));
}

void Calculator::editFormula(char symbol, std::string formula) {
    if (findEditableOperation(symbol) == nullptr) {
        throw std::invalid_argument("можно редактировать только добавленные операции");
    }
    operations_.replace(symbol, std::make_unique<FormulaOperation>(std::move(formula)));
}

const Operation* Calculator::findEditableOperation(char symbol) const {
    return dynamic_cast<const FormulaOperation*>(operations_.find(symbol));
}

double Calculator::calculate(char symbol, double left, double right) {
    const Operation* operation = operations_.find(symbol);
    if (operation == nullptr) {
        throw std::invalid_argument("неизвестная операция");
    }

    const double result = operation->calculate(left, right);
    if (!std::isfinite(result)) {
        throw std::runtime_error("результат вне диапазона чисел");
    }

    std::ostringstream expression;
    expression << std::setprecision(std::numeric_limits<double>::digits10)
               << left << ' ' << symbol << ' ' << right;
    if (dynamic_cast<const FormulaOperation*>(operation) != nullptr) {
        expression << " [" << operation->name() << ']';
    }
    history_.add({expression.str(), result});
    return result;
}

double Calculator::calculateExpression(const std::string& expression) {
    const double result = Expression::evaluateNumeric(expression);
    history_.add({expression, result});
    return result;
}

const OperationRegistry& Calculator::operations() const {
    return operations_;
}

const CalculationHistory& Calculator::history() const {
    return history_;
}
