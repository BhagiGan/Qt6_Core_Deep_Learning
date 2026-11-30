#ifdef _WIN32
#include <windows.h>
#include <iostream>

using AddFunction = int (*)(int, int);

int main() {
    HMODULE library = LoadLibraryA("MathLibrary.dll");
    if (library == nullptr) {
        std::cout << "DLL loading failed\n";
        return 1;
    }

    auto add = reinterpret_cast<AddFunction>(GetProcAddress(library, "add"));
    if (add == nullptr) {
        std::cout << "Function not found\n";
        FreeLibrary(library);
        return 1;
    }

    std::cout << "add(10, 20) via LoadLibraryA = " << add(10, 20) << '\n';
    FreeLibrary(library);
    return 0;
}
#else
#include <iostream>
int main() {
    std::cout << "Windows LoadLibraryA example.\n";
    return 0;
}
#endif
