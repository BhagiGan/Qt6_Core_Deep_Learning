#include <iostream>
#include <string>

class Employee {
private:
    std::string name;
    double salary;
    mutable int displayCount = 0;

public:
    Employee(const std::string& name, double salary)
        : name(name), salary(salary) {}

    void display() const {
        displayCount++;
        std::cout << name << " " << salary << " (viewed " << displayCount << "x)\n";
    }

    double getSalary() const {
        return salary;
    }

    void setSalary(double newSalary) {
        salary = newSalary;
    }
};

int main() {
    Employee e1("Ganesh", 50000);
    e1.display();
    std::cout << "Salary: " << e1.getSalary() << '\n';

    e1.setSalary(60000);
    e1.display();

    const Employee readOnlyEmployee("Rahul", 70000);
    readOnlyEmployee.display(); // Only const member functions are callable on const objects

    int value = 25;
    const int* ptrToConst = &value;
    int* const constPtr = &value;
    const int* const constPtrToConst = &value;

    *constPtr = 30;
    std::cout << "ptrToConst=" << *ptrToConst << ", constPtrToConst=" << *constPtrToConst << '\n';

    return 0;
}
