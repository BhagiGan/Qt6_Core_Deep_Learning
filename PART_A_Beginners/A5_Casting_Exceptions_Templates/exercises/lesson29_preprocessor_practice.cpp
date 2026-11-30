#include <iostream>

// Practice: Preprocessor, Macros, #define, #ifdef, and #if (Lesson 29)
#define DEBUG_MODE
#define APP_VERSION 2

int main() {
#ifdef DEBUG_MODE
    std::cout << "Debug information enabled\n";
#endif

#if APP_VERSION == 1
    std::cout << "Version 1\n";
#elif APP_VERSION == 2
    std::cout << "Version 2\n";
#else
    std::cout << "Unknown version\n";
#endif

    // Experiments:
    // 1. Comment out `#define DEBUG_MODE` and rebuild.
    // 2. Change `APP_VERSION` to 1, then 5, and observe the output.
    // 3. Replace `#ifdef DEBUG_MODE` with `#ifndef DEBUG_MODE` (or add an #else branch).

    return 0;
}
