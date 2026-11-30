#include <iostream>
#include <string>

class Employee {
private:
    std::string name;
    int age;

public:
    inline static int employeeCount = 0;

    Employee(const std::string& name, int age)
        : name(name), age(age) {
        employeeCount++;
    }

    Employee& setAge(int age) {
        this->age = age;
        return *this;
    }

    void display() const {
        std::cout << "Name: " << name << '\n';
        std::cout << "Age: " << age << '\n';
    }

    static void displayCount() {
        std::cout << "Total employees: " << employeeCount << '\n';
    }
};

int main() {
    Employee e1("Ganesh", 25);
    Employee e2("Rahul", 28);

    e1.setAge(26);

    e1.display();
    e2.display();

    Employee::displayCount();

    return 0;
}
