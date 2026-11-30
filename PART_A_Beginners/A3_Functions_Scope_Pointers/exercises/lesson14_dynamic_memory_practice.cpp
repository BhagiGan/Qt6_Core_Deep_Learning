#include <iostream>

// Practice: Dynamic Memory Allocation (Lesson 14)
// Rules:
// - Write Exercises 1-2 yourself without copying from reading.md.
// - Match every `new` with `delete`, and every `new[]` with `delete[]`.
// - Reset released pointers to nullptr.

// Exercise 3 (Memory leak investigation):
// Trace what happens when createNumber() returns and explain why memory leaks.
void createNumber() {
    int* ptr = new int(50);
    (void)ptr;
}

int main() {
    // TODO 1 (Dynamic integer):
    // - Allocate an int(100) with `new`.
    // - Print its value.
    // - Change it to 200 and print again.
    // - Release with `delete` and set the pointer to nullptr.

    // TODO 2 (Dynamic array):
    // - Ask the user how many numbers they want to enter (validate size > 0).
    // - Allocate `new int[size]`, read the numbers, and compute/print their sum.
    // - Release with `delete[]` and set the pointer to nullptr.

    // Note for Exercise 4 (Qt ownership):
    // Try creating a QWidget with two dynamically allocated child QPushButtons
    // (`new QPushButton("...", &window)`) in a Qt Widgets target and inspect destruction.

    return 0;
}
