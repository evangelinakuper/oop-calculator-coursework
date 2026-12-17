@echo off
setlocal
pushd "%~dp0" || exit /b 1

g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -static ^
    -finput-charset=UTF-8 -fexec-charset=UTF-8 ^
    main.cpp Calculator.cpp CalculationHistory.cpp ^
    OperationRegistry.cpp ConsoleApp.cpp ^
    Addition.cpp Subtraction.cpp ^
    Multiplication.cpp Division.cpp Expression.cpp FormulaOperation.cpp ^
    -o Calculator.exe

set "buildExitCode=%errorlevel%"
popd
exit /b %buildExitCode%
