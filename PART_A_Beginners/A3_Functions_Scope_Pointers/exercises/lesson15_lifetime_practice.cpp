#include <iostream>

// Practice: Stack vs Heap, Object Lifetime, and Dangling Pointers (Lesson 15)

// TODO 1 (Scope & lifetime):
// Predict which of a, b, c are alive at each line before running:
void scopeExercise() {
    int a = 10;
    {
        int b = 20;
        std::cout << a << ' ' << b << '\n';
    }
    int c = 30;
    std::cout << a << ' ' << c << '\n';
}

// TODO 2 (Find the bug):
// Explain why returning `&value` is dangerous, and rewrite this function safely:
// int* createValue() {
//     int value = 50;
//     return &value;
// }

// TODO 3 (Dangling pointer):
// Identify the dangling-pointer bug in the commented snippet below and fix it cleanly:
void danglingExercise() {
    // int* ptr = new int(100);
    // delete ptr;
    // std::cout << *ptr << '\n';
}

// TODO 4 (Lifetime comparison):
// Write a function that creates one local int and one dynamically allocated int,
// returns the dynamic int's pointer (remembering to delete it in main!),
// and explain in a comment which object survives after returning and why.

int main() {
    scopeExercise();
    danglingExercise();

    // Note for Exercise 5 (Qt ownership):
    // In a Qt Widgets project, create a QWidget with three child QPushButtons
    // and observe child destruction when the parent window is destroyed.

    return 0;
}
