#pragma once

#include <optional>

class Calculator;

class ConsoleApp {
public:
    explicit ConsoleApp(Calculator& calculator);
    void run();

private:
    enum class OperationAction { Add, Edit };

    void printMenu() const;
    void printHistory() const;
    std::optional<double> readNumber(const char* prompt) const;
    bool configureOperation(OperationAction action);
    bool evaluateExpression();
    bool performCalculation(char symbol);

    Calculator& calculator_;
};
