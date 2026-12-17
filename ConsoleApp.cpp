#include "ConsoleApp.h"

#include "Calculator.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

ConsoleApp::ConsoleApp(Calculator& calculator)
    : calculator_(calculator) {}

void ConsoleApp::run() {
    std::cout << std::setprecision(std::numeric_limits<double>::digits10);
    std::cout << "Калькулятор с расширяемыми операциями\n";

    std::string line;
    while (true) {
        printMenu();
        if (!std::getline(std::cin, line)) {
            return;
        }

        std::istringstream input(line);
        char command;
        char extra;
        if (!(input >> command) || (input >> extra)) {
            std::cout << "Ошибка: выберите команду из меню.\n";
            continue;
        }

        if (command == '0') {
            return;
        }
        if (command == '1') {
            printHistory();
            continue;
        }
        if (command == '2' || command == '3') {
            const auto action = command == '2' ? OperationAction::Add : OperationAction::Edit;
            if (!configureOperation(action)) {
                return;
            }
            continue;
        }
        if (command == '4') {
            if (!evaluateExpression()) {
                return;
            }
            continue;
        }
        if (calculator_.operations().find(command) == nullptr) {
            std::cout << "Ошибка: выберите команду из меню.\n";
            continue;
        }
        if (!performCalculation(command)) {
            return;
        }
    }
}

void ConsoleApp::printMenu() const {
    std::cout << '\n';
    for (const auto& [symbol, operation] : calculator_.operations().entries()) {
        std::cout << symbol << "  " << operation->name() << '\n';
    }
    std::cout << "1  история\n"
              << "2  добавить операцию\n"
              << "3  изменить свою операцию\n"
              << "4  вычислить выражение\n"
              << "0  выход\nВыберите команду: ";
}

void ConsoleApp::printHistory() const {
    const auto& history = calculator_.history().entries();
    if (history.empty()) {
        std::cout << "История пока пуста.\n";
        return;
    }

    std::cout << "История вычислений\n";
    for (const auto& entry : history) {
        std::cout << entry.expression << " = " << entry.result << '\n';
    }
}

std::optional<double> ConsoleApp::readNumber(const char* prompt) const {
    std::string line;
    while (std::cout << prompt && std::getline(std::cin, line)) {
        std::replace(line.begin(), line.end(), ',', '.');
        std::istringstream input(line);
        double value;
        char extra;
        if ((input >> value) && !(input >> extra) && std::isfinite(value)) {
            return value;
        }
        std::cout << "Ошибка: введите одно число.\n";
    }
    return std::nullopt;
}

bool ConsoleApp::configureOperation(OperationAction action) {
    const bool editing = action == OperationAction::Edit;
    std::string line;
    std::cout << (editing ? "Знак операции, которую меняем: "
                          : "Знак новой операции (например ^ или m): ");
    if (!std::getline(std::cin, line)) {
        return false;
    }

    std::istringstream input(line);
    char symbol;
    char extra;
    if (!(input >> symbol) || (input >> extra)) {
        std::cout << "Ошибка: введите один знак.\n";
        return true;
    }

    if (editing) {
        const auto* operation = calculator_.findEditableOperation(symbol);
        if (operation == nullptr) {
            std::cout << "Ошибка: можно редактировать только добавленные операции.\n";
            return true;
        }
        std::cout << "Сейчас: " << operation->name() << '\n';
    }

    std::cout << "Формула (латинские a и b, например a^b): ";
    if (!std::getline(std::cin, line)) {
        return false;
    }

    try {
        if (editing) {
            calculator_.editFormula(symbol, std::move(line));
            std::cout << "Операция " << symbol << " изменена.\n";
        } else {
            calculator_.addFormula(symbol, std::move(line));
            std::cout << "Операция " << symbol << " добавлена.\n";
        }
    } catch (const std::invalid_argument& error) {
        std::cout << "Ошибка: " << error.what() << '\n';
    }
    return true;
}

bool ConsoleApp::evaluateExpression() {
    std::string line;
    std::cout << "Введите выражение (например (8+2)*3): ";
    if (!std::getline(std::cin, line)) {
        return false;
    }

    try {
        const double result = calculator_.calculateExpression(line);
        std::cout << "Результат: " << result << '\n';
    } catch (const std::invalid_argument& error) {
        std::cout << "Ошибка: " << error.what() << '\n';
    } catch (const std::runtime_error& error) {
        std::cout << "Ошибка: " << error.what() << '\n';
    }
    return true;
}

bool ConsoleApp::performCalculation(char symbol) {
    const auto left = readNumber("Первое число: ");
    if (!left) {
        return false;
    }
    const auto right = readNumber("Второе число: ");
    if (!right) {
        return false;
    }

    try {
        const double result = calculator_.calculate(symbol, *left, *right);
        std::cout << "Результат: " << result << '\n';
    } catch (const std::runtime_error& error) {
        std::cout << "Ошибка: " << error.what() << '\n';
    }
    return true;
}
