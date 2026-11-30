#include <iostream>

namespace Employee {
    void display() {
        std::cout << "Employee details\n";
    }
}

namespace Product {
    void display() {
        std::cout << "Product details\n";
    }
}

namespace Company::Employee::Management {
    void printReport() {
        std::cout << "Management report\n";
    }
}

namespace Company::Database {
    void connect() {
        std::cout << "Database connected\n";
    }
}

int main() {
    Employee::display();
    Product::display();

    Company::Database::connect();

    namespace EmpMgmt = Company::Employee::Management;
    EmpMgmt::printReport();

    return 0;
}
