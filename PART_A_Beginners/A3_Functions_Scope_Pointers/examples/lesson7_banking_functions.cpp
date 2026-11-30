#include <iostream>

double calculateBalance(double balance, double deposit) {
    return balance + deposit;
}

int main() {
    double currentBalance = 5000.0;
    double depositAmount = 1500.0;

    currentBalance = calculateBalance(currentBalance, depositAmount);

    std::cout << "Updated balance: " << currentBalance << '\n';

    return 0;
}
