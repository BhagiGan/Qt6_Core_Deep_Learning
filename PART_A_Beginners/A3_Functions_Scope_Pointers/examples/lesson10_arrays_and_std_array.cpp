#include <array>
#include <iostream>

void averageExample() {
    int marks[5] = {85, 90, 78, 95, 88};
    int sum = 0;

    for (int i = 0; i < 5; i++) {
        sum = sum + marks[i];
    }

    double average = static_cast<double>(sum) / 5;

    std::cout << "Total: " << sum << '\n';
    std::cout << "Average: " << average << '\n';
}

void stdArrayExample() {
    std::array<int, 5> marks = {85, 90, 78, 95, 88};

    std::cout << "std::array elements (size " << marks.size() << "): ";
    for (std::size_t i = 0; i < marks.size(); i++) {
        std::cout << marks.at(i) << ' ';
    }
    std::cout << '\n';
}

int main() {
    averageExample();
    stdArrayExample();
    return 0;
}
