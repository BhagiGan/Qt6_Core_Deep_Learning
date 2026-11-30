#include <iostream>

int main() {
    int choice;

    do {
        std::cout << "\n--- Utility Menu ---\n";
        std::cout << "1. Display message\n";
        std::cout << "2. Display balance\n";
        std::cout << "3. Exit\n";

        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cout << "Hello! Welcome.\n";
        } else if (choice == 2) {
            std::cout << "Balance: 5000\n";
        } else if (choice == 3) {
            std::cout << "Exiting application...\n";
        } else {
            std::cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}
