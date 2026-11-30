#include <iostream>

// Practice: The `this` Pointer and `static` Members (Lesson 18)
// Rules:
// - Write each part yourself without copying from reading.md.

// TODO 1-5 (BankAccount class):
// - Create `BankAccount` with a private `double balance` member.
// - In the constructor, initialize `balance` using `this->balance`.
// - Add a method that updates `balance` (e.g., deposit or setBalance) and returns `*this`
//   by reference (`BankAccount&`) so calls can be chained.
// - Add a static `accountCount` member (`inline static int accountCount = 0;`)
//   and increment it whenever a new `BankAccount` is constructed.
// - Add `static void displayAccountCount()`.

int main() {
    // Construct a couple of BankAccount objects, test chained updates,
    // and call `BankAccount::displayAccountCount()` directly.

    return 0;
}
