#include <iostream>
#include "Calculator.h"

int main() {
    Calculator calc;
    std::cout << "add(10, 20) = " << calc.add(10, 20) << '\n';

    // TODO 2: Call subtract, multiply, and divide (including divide-by-zero test).

    // TODO 3 (Error experiments):
    // 1. Temporarily remove Calculator.cpp from CMakeLists.txt, rebuild, and note the linker error.
    // 2. Restore Calculator.cpp, then temporarily call `calc.square(5)` and note the compiler error.

    return 0;
}
