#include <iostream>

int main() {
    const int monthsInYear = 12;

    int monthlySalary = 30000;
    int yearlySalary = monthlySalary * monthsInYear;

    std::cout << "Monthly salary: " << monthlySalary << '\n';
    std::cout << "Yearly salary: " << yearlySalary << '\n';

    return 0;
}
