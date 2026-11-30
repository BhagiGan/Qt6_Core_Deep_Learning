#include <iostream>

void countDown(int number) {
    if (number == 0) {
        return;
    }
    std::cout << number << '\n';
    countDown(number - 1);
}

void showUnwinding(int number) {
    if (number == 0) {
        return;
    }
    showUnwinding(number - 1);
    std::cout << number << '\n';
}

int factorial(int number) {
    if (number == 0) {
        return 1;
    }
    return number * factorial(number - 1);
}

int main() {
    std::cout << "Countdown:\n";
    countDown(5);

    std::cout << "Stack unwinding:\n";
    showUnwinding(3);

    std::cout << "Factorial(5): " << factorial(5) << '\n';
    return 0;
}
