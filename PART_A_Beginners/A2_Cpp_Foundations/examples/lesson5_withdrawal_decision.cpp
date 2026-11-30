#include <iostream>

int main() {
    int balance = 5000;
    int withdrawal = 3000;

    if (withdrawal <= balance) {
        balance = balance - withdrawal;
        std::cout << "Withdrawal successful!\n";
        std::cout << "Remaining balance: " << balance << '\n';
    } else {
        std::cout << "Insufficient balance!\n";
    }

    return 0;
}
