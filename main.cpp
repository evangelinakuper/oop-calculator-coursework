#include "Calculator.h"
#include "ConsoleApp.h"
#include "OperationRegistry.h"
#include "Addition.h"
#include "Division.h"
#include "Multiplication.h"
#include "Subtraction.h"

#include <memory>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    OperationRegistry operations;
    operations.add('+', std::make_unique<Addition>());
    operations.add('-', std::make_unique<Subtraction>());
    operations.add('*', std::make_unique<Multiplication>());
    operations.add('/', std::make_unique<Division>());

    Calculator calculator(std::move(operations));
    ConsoleApp app(calculator);
    app.run();
}
