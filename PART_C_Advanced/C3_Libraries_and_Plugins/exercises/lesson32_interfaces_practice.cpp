#include <iostream>
#include <string>

// Practice: DLL Loading & Plugin Interfaces (Lesson 32)
//
// TODO A (Explain in comments in your own words):
// - LoadLibraryA():
// - GetProcAddress():
// - FreeLibrary():

// TODO B (Abstract interface + concrete implementations):
// Define an abstract `IDevice` class with:
//   virtual ~IDevice() = default;
//   virtual std::string deviceName() const = 0; // (or QString in a Qt target)
// Then implement `CpuDevice` and `DiskDevice` inheriting from `IDevice`.

// TODO C (Design reflection in comments):
// Why does the host Application depend on `IDevice` rather than concrete
// `CpuPlugin` and `DiskPlugin` classes directly?

int main() {
    // Instantiate CpuDevice and DiskDevice and access both via `IDevice*` or `const IDevice&`.

    return 0;
}
