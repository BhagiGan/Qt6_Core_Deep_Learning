#include <iostream>

class Employee {
public:
    virtual void work() const = 0;
    virtual ~Employee() = default;
};

class Developer : public Employee {
public:
    void work() const override {
        std::cout << "Developer writes code\n";
    }
};

class Manager : public Employee {
public:
    void work() const override {
        std::cout << "Manager manages projects\n";
    }
};

void assignWork(const Employee& employee) {
    employee.work();
}

int main() {
    Developer developer;
    Manager manager;

    assignWork(developer);
    assignWork(manager);

    return 0;
}
