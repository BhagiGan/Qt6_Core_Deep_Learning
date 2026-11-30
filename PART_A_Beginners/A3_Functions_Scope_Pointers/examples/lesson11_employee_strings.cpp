#include <iostream>
#include <string>

int main() {
    std::string firstName;
    std::string lastName;
    std::string department;

    std::cout << "Enter first name: ";
    std::getline(std::cin, firstName);

    std::cout << "Enter last name: ";
    std::getline(std::cin, lastName);

    std::cout << "Enter department: ";
    std::getline(std::cin, department);

    std::string fullName = firstName + " " + lastName;

    std::cout << "\nEmployee Details\n";
    std::cout << "Name: " << fullName << '\n';
    std::cout << "Department: " << department << '\n';
    std::cout << "Name length: " << fullName.length() << '\n';

    return 0;
}
