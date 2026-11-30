#include <iostream>
#include <limits>
#include <string>

int main() {
    int age;
    std::string fullName;

    std::cout << "Enter age: ";
    std::cin >> age;

    // Discard leftover newline before reading the full line.
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter full name: ";
    std::getline(std::cin, fullName);

    std::cout << "Age: " << age << '\n';
    std::cout << "Name: " << fullName << '\n';

    return 0;
}
