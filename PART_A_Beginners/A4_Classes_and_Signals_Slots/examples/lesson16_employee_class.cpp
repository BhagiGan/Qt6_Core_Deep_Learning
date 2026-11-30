#include <iostream>
#include <string>

class Employee {
private:
    std::string name;
    int age = 0;
    double salary = 0;

public:
    void setDetails(const std::string& employeeName, int employeeAge, double employeeSalary) {
        if (employeeAge > 0 && employeeSalary >= 0) {
            name = employeeName;
            age = employeeAge;
            salary = employeeSalary;
        }
    }

    void displayDetails() const {
        std::cout << "Employee: " << name << '\n';
        std::cout << "Age: " << age << '\n';
        std::cout << "Salary: " << salary << '\n';
    }

    double getSalary() const {
        return salary;
    }
};

int main() {
    Employee employee1;
    employee1.setDetails("Ganesh", 25, 50000);
    employee1.displayDetails();

    return 0;
}
