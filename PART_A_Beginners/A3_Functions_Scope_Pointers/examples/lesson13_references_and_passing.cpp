#include <iostream>
#include <string>

void changeByValue(int x) {
    x = 100;
}

void changeByPointer(int* x) {
    if (x != nullptr) {
        *x = 100;
    }
}

void changeByReference(int& x) {
    x = 200;
}

void displayName(const std::string& name) {
    std::cout << "Name (const ref): " << name << '\n';
}

int main() {
    int number = 10;

    changeByValue(number);
    std::cout << "After changeByValue: " << number << '\n';

    changeByPointer(&number);
    std::cout << "After changeByPointer: " << number << '\n';

    changeByReference(number);
    std::cout << "After changeByReference: " << number << '\n';

    std::string employeeName = "Ganesh";
    displayName(employeeName);

    return 0;
}
