#include <iostream>

#define DEBUG_MODE
#define APP_VERSION 2

constexpr int square(int x) {
    return x * x;
}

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

#ifdef _WIN32
    std::cout << "Platform: Windows\n";
#elif defined(__linux__)
    std::cout << "Platform: Linux\n";
#else
    std::cout << "Platform: Other\n";
#endif

    std::cout << "constexpr square(2 + 3) = " << square(2 + 3) << '\n';
    return 0;
}
