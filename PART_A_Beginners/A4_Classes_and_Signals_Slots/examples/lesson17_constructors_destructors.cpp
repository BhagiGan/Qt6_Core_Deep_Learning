#include <iostream>
#include <string>

class Employee {
private:
    std::string name;
    int age;
    double salary;

public:
    // Default constructor
    Employee() : name("Unknown"), age(0), salary(0.0) {
        std::cout << "Employee created\n";
    }

    // Parameterized constructor
    Employee(const std::string& n, int a, double s)
        : name(n), age(a), salary(s) {
        std::cout << "Employee created: " << name << '\n';
    }

    void display() const {
        std::cout << "Name: " << name << '\n';
        std::cout << "Age: " << age << '\n';
        std::cout << "Salary: " << salary << '\n';
    }

    // Destructor (print used only to demonstrate object lifetime)
    ~Employee() {
        std::cout << "Employee destroyed: " << name << '\n';
    }
};

int main() {
    Employee e1;
    Employee e2("Ganesh", 25, 50000);

    e1.display();
    e2.display();

    return 0;
}
