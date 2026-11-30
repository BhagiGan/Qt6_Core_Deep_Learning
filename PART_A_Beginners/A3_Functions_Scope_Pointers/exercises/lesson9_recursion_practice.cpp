#include <iostream>

// Practice: Recursion (Lesson 9)
// Rules:
// - Write Exercises 1-3 yourself from memory.
// - For Exercise 4, predict the output on paper BEFORE compiling and running!

// TODO 1 (Countdown):
// Define `void countdown10(int number)` to recursively print 10 down to 1.

// TODO 2 (Sum of numbers):
// Define `int sum(int number)` to compute 1 + 2 + ... + number (sum(5) == 15).

// TODO 3 (Factorial):
// Define `int factorial(int number)` from memory without peeking at reading.md.

// Exercise 4 (Predict the output before calling in main):
void display(int number) {
    if (number == 0) {
        return;
    }
    std::cout << number << '\n';
    display(number - 1);
    std::cout << number << '\n';
}

int main() {
    // Test Exercises 1-3 here, and verify your Exercise 4 prediction with display(3).

    return 0;
}
