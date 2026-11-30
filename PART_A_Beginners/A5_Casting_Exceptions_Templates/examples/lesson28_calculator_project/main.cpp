#include <iostream>
#include "Calculator.h"

int main() {
    Calculator calc;
    int result = calc.add(10, 20);
    std::cout << "Result: " << result << '\n';
    return 0;
}
