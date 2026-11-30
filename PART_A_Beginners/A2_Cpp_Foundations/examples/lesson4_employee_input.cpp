#include <iostream>
#include <string>

int main() {
    std::string employeeName;
    int employeeAge;
    double employeeSalary;

    std::cout << "Enter employee name: ";
    std::getline(std::cin, employeeName);

    std::cout << "Enter employee age: ";
    std::cin >> employeeAge;

    std::cout << "Enter employee salary: ";
    std::cin >> employeeSalary;

    std::cout << "\n--- Employee Details ---\n";
    std::cout << "Name: " << employeeName << '\n';
    std::cout << "Age: " << employeeAge << '\n';
    std::cout << "Salary: " << employeeSalary << '\n';

    return 0;
}
