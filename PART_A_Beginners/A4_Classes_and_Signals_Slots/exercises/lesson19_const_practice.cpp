#include <iostream>
#include <string>

// Practice: const Correctness (Lesson 19)
// Rules:
// - Write each part yourself without copying from reading.md.

// TODO 1 (Product class):
// - Create `Product` with private `name` (std::string) and `price` (double).
// - Add a constructor initializing both.
// - Add `display() const` and `getPrice() const`.
// - Add `setPrice(double newPrice)` (non-const).

// TODO 3 (const reference parameter):
// Define `void printProduct(const Product& p)` and check that calling `p.setPrice(...)`
// inside it is rejected by the compiler.

int main() {
    // TODO 2 (const object test):
    // Create a `const Product` object and test calling display(), getPrice(), and setPrice().
    // Comment out whichever call the compiler rejects and note why.

    // TODO 4 (Four pointer declarations):
    // Create `int value = 10;` and `int other = 20;`, then declare:
    // - int* p1
    // - const int* p2
    // - int* const p3
    // - const int* const p4
    // Test modifying `*p` and reassigning `p = &other;` on each to verify which compile.

    return 0;
}
