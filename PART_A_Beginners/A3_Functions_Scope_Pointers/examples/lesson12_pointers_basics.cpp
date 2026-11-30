#include <iostream>

void changeAge(int* ptr) {
    if (ptr != nullptr) {
        *ptr = 30;
    }
}

int main() {
    int age = 25;
    int* ptr = &age;

    std::cout << "Value: " << age << '\n';
    std::cout << "Address (&age): " << &age << '\n';
    std::cout << "Pointer stores (ptr): " << ptr << '\n';
    std::cout << "Value through pointer (*ptr): " << *ptr << '\n';

    changeAge(&age);
    std::cout << "After changeAge(&age): " << age << '\n';

    int* emptyPtr = nullptr;
    if (emptyPtr != nullptr) {
        std::cout << *emptyPtr << '\n';
    } else {
        std::cout << "emptyPtr is nullptr (safe check avoided dereference)\n";
    }

    return 0;
}
