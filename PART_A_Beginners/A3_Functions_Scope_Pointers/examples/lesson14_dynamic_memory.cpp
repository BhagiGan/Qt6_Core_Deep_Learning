#include <iostream>
#include <memory>

void rawDynamicIntExample() {
    int* ptr = new int(25);
    std::cout << "Raw new int: " << *ptr << '\n';

    *ptr = 50;
    std::cout << "Updated raw int: " << *ptr << '\n';

    delete ptr;
    ptr = nullptr;
}

void smartPointerExample() {
    std::unique_ptr<int> ptr = std::make_unique<int>(25);
    std::cout << "unique_ptr int: " << *ptr << '\n';

    *ptr = 50;
    std::cout << "Updated unique_ptr int: " << *ptr << '\n';
    // Automatically freed when `ptr` leaves scope (RAII).
}

void dynamicArrayExample() {
    const int size = 3;
    int* salaries = new int[size]{30000, 45000, 60000};

    std::cout << "Dynamic array salaries: ";
    for (int i = 0; i < size; i++) {
        std::cout << salaries[i] << ' ';
    }
    std::cout << '\n';

    delete[] salaries;
    salaries = nullptr;
}

int main() {
    rawDynamicIntExample();
    smartPointerExample();
    dynamicArrayExample();
    return 0;
}
