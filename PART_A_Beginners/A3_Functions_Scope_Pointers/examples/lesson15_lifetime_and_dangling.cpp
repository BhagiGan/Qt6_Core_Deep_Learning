#include <iostream>
#include <memory>

int* createDynamicNumber() {
    int* ptr = new int(100);
    return ptr;
}

int createValueNumber() {
    int number = 100;
    return number; // Safe: returns a copy by value, not &number
}

int main() {
    // Nested scope demonstration
    int age = 25;
    {
        int salary = 50000;
        std::cout << "Inside inner scope: age=" << age << ", salary=" << salary << '\n';
    }
    std::cout << "Outside inner scope: age=" << age << '\n';

    // Dynamic lifetime outliving its creator function
    int* result = createDynamicNumber();
    std::cout << "Dynamic number: " << *result << '\n';

    // Safe cleanup prevents dangling pointer dereference
    delete result;
    result = nullptr;
    if (result != nullptr) {
        std::cout << *result << '\n';
    }

    // Modern C++ explicit ownership
    std::unique_ptr<int> owned = std::make_unique<int>(createValueNumber());
    std::cout << "Owned unique_ptr value: " << *owned << '\n';

    return 0;
}
