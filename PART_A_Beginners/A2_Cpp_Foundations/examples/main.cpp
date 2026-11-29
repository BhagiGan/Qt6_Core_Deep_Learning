#include <iostream>

int main() {
    const int passingScore = 40;
    int score{};

    std::cout << "Enter your score: ";
    if (!(std::cin >> score)) {
        std::cerr << "Please enter a valid whole number.\n";
        return 1;
    }

    if (score < 0 || score > 100) {
        std::cout << "Score must be between 0 and 100.\n";
    } else if (score >= passingScore) {
        std::cout << "Pass\n";
    } else {
        std::cout << "Try again\n";
    }
}
