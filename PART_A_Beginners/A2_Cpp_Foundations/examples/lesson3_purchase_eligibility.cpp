#include <iostream>

int main() {
    int stock = 5;
    double walletBalance = 2500.0;
    double itemPrice = 1500.0;

    bool itemAvailable = stock > 0;
    bool canAfford = walletBalance >= itemPrice;
    bool canPurchase = itemAvailable && canAfford;

    std::cout << "Item available: " << itemAvailable << '\n';
    std::cout << "Can afford: " << canAfford << '\n';
    std::cout << "Can purchase: " << canPurchase << '\n';

    return 0;
}
