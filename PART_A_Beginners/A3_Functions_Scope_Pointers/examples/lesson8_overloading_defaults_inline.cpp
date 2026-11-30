#include <iostream>

// Function overloading
int multiply(int a, int b) {
    return a * b;
}

double multiply(double a, double b) {
    return a * b;
}

// Default argument
double calculateBill(double price, int quantity = 1) {
    return price * quantity;
}

// Inline function
inline bool isAvailable(int stock) {
    return stock > 0;
}

int main() {
    std::cout << "Integer multiplication: " << multiply(5, 4) << '\n';
    std::cout << "Decimal multiplication: " << multiply(2.5, 4.0) << '\n';
    std::cout << "Bill: " << calculateBill(500) << '\n';
    std::cout << "Bill: " << calculateBill(500, 3) << '\n';

    if (isAvailable(10)) {
        std::cout << "Product available\n";
    }

    return 0;
}
