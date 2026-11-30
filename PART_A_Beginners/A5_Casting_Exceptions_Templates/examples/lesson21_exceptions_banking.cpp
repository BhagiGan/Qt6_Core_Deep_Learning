#include <iostream>
#include <stdexcept>

class BankAccount {
private:
    double balance;

public:
    explicit BankAccount(double initialBalance) : balance(initialBalance) {
        if (initialBalance < 0) {
            throw std::invalid_argument("Initial balance cannot be negative");
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            throw std::invalid_argument("Withdrawal amount must be positive");
        }
        if (amount > balance) {
            throw std::runtime_error("Insufficient balance");
        }
        balance -= amount;
        std::cout << "Withdrawal successful\n";
    }

    void displayBalance() const {
        std::cout << "Balance: " << balance << '\n';
    }
};

int main() {
    try {
        BankAccount account(2000);
        account.withdraw(5000);
        account.displayBalance();
    } catch (const std::invalid_argument& error) {
        std::cout << "Invalid input: " << error.what() << '\n';
    } catch (const std::runtime_error& error) {
        std::cout << "Transaction failed: " << error.what() << '\n';
    }

    return 0;
}
