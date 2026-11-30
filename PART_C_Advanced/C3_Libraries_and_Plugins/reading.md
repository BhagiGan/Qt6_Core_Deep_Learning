# C3 Libraries and Plugins

## Lesson 31: Static Libraries vs. Dynamic Libraries

*(Continuing from [A5 — Lesson 30: CMake & Build Systems](../../PART_A_Beginners/A5_Casting_Exceptions_Templates/reading.md#lesson-30-build-systems-cmake-and-how-qt-projects-are-built))*

### 1. The problem: Duplicating reusable code across applications
Copying logging, math, file, or networking utilities into App A, App B, and App C forces every bug fix to be repeated across every app. Packaging shared code as a **library** lets multiple applications reuse one compiled implementation.

### 2. What is a library?
A library typically provides:
- **Header files (`.h`):** declarations and public interfaces.
- **Compiled implementation:** machine-code/object archives or shared binaries (a header alone is not the compiled library).

### 3. Static libraries (`.lib` / `.a`)
During linking, the linker copies the required compiled code from the static library directly into the executable (`Application.exe`).
- **Pros:** No separate runtime DLL for that library; simpler single-file distribution; deterministic linked version.
- **Cons:** Larger executable; updating the library requires relinking each app; code is duplicated across executables.

| Platform | Common static library extension |
|---|---|
| Windows | `.lib` *(note: `.lib` can also be a DLL import library)* |
| Linux / macOS | `.a` |

### 4. Dynamic libraries (`.dll` / `.so` / `.dylib`)
The library remains in a separate binary file loaded at startup by the OS loader (or explicitly at runtime via Windows `LoadLibrary()` or Qt's `QLibrary`).
- **Pros:** Smaller executables; shared across apps; compatible updates can replace the DLL without rebuilding apps.
- **Cons:** Required DLLs must be present and compatible at runtime; missing or mismatched DLLs prevent launch.

| Platform | Common dynamic library extension |
|---|---|
| Windows | `.dll` |
| Linux | `.so` |
| macOS | `.dylib` |

### 5. Static vs. dynamic comparison

| Feature | Static library | Dynamic library |
|---|---|---|
| Extensions | `.lib` (Win), `.a` (Linux/macOS) | `.dll` (Win), `.so` (Linux), `.dylib` (macOS) |
| Incorporated into executable? | Yes (required code) | No (stays separate) |
| Separate runtime file needed? | Usually no | Yes |
| Executable size | Usually larger | Often smaller |
| Updating library | Relink application | Replace compatible binary separately |

### 6. Windows import libraries (`.lib` + `.dll`)
When building a Windows DLL, MSVC typically produces **both** `MathLibrary.dll` (the runtime implementation) and `MathLibrary.lib` (an **import library** telling the linker how to bind against the DLL's exports). A `.lib` filename alone does not tell you whether it is a static library or an import library.

### 7. Creating a library with CMake
See [lesson31_math_library/](examples/lesson31_math_library/):

```cmake
cmake_minimum_required(VERSION 3.16)
project(MathProject LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

add_library(MathLibrary STATIC MathLibrary.cpp)
target_include_directories(MathLibrary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(MathApp main.cpp)
target_link_libraries(MathApp PRIVATE MathLibrary)
```

- `add_library(MathLibrary STATIC ...)` builds a static library; changing `STATIC` to `SHARED` builds a dynamic library.
- `target_include_directories(... PUBLIC ...)` exposes the header directory to both the library and any target linking to it.
- `target_link_libraries(MathApp PRIVATE MathLibrary)` links `MathApp` against `MathLibrary`.

### 8. How Qt uses dynamic libraries & deployment
Qt ships modules as dynamic libraries (`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`) so multiple apps share common Qt binaries. Copying only `MyQtApp.exe` to another Windows machine fails if those DLLs are missing; Qt's `windeployqt MyQtApp.exe` collects required runtime dependencies for deployment (covered further in [C5 — Testing and Deployment](../C5_Testing_and_Deployment/reading.md)).

### 9. Choosing static vs. dynamic

| Situation | Possible choice |
|---|---|
| Small standalone utility | Static linking simplifies distribution |
| Large app with shared modules / plugins | Dynamic libraries & plugin loading |
| Multiple apps sharing one library / independent updates | Dynamic libraries |

### 10. Practice exercise
Starter folder: [lesson31_static_vs_shared/](exercises/lesson31_static_vs_shared/)

Build the `MathLibrary` + `MathApp` project twice—once with `STATIC` and once with `SHARED`—then inspect the generated artifacts and runtime file requirements. *(On Windows with MSVC, shared libraries need symbol export/import declarations such as `Q_DECL_EXPORT` / `Q_DECL_IMPORT`, covered next.)*

### 11. Lesson recap
1. A **library** packages reusable compiled code + headers.
2. A **static library** links its required code directly into the executable.
3. A **dynamic library** stays separate and must be discoverable at runtime.

**Next up:** Lesson 32: DLL Loading, Symbol Export/Import, and Qt Plugins — discovering dynamic libraries, exporting symbols across DLL boundaries, and loading Qt plugins at runtime.

---

## Lesson 32: DLL Loading, Symbol Export/Import, and Qt Plugins

### 1. The problem: Extensibility without rebuilding
Adding GPU, disk, or temperature monitors to Qt System Monitor—or letting users drop in new modules—should not require recompiling the entire main executable. Dynamic libraries and plugins let an application load new modules following an agreed interface.

### 2. How Windows loads a DLL
- **Load-time dynamic linking:** Executable links against an import library (`MathLibrary.lib`); the Windows loader resolves and loads `MathLibrary.dll` automatically at startup (or fails to start if missing).
- **Run-time dynamic linking:** Application loads the DLL on demand with Windows APIs:

| Function | Purpose |
|---|---|
| `LoadLibrary()` | Loads a DLL and returns an `HMODULE` handle |
| `GetProcAddress()` | Resolves an exported symbol/function address |
| `FreeLibrary()` | Releases your reference to the loaded DLL |

### 3. Exporting & importing symbols (`dllexport` / `dllimport`)
- `__declspec(dllexport)` tells the Windows compiler/linker to export a symbol from a DLL.
- `__declspec(dllimport)` tells a consumer executable that the symbol is imported from a DLL.

### 4. Professional Windows DLL header pattern
See [lesson32_dll_export_and_load/](examples/lesson32_dll_export_and_load/):

```cpp
#ifndef MATHLIBRARY_H
#define MATHLIBRARY_H

#ifdef MATHLIBRARY_BUILD
    #define MATHLIBRARY_API __declspec(dllexport)
#else
    #define MATHLIBRARY_API __declspec(dllimport)
#endif

extern "C" MATHLIBRARY_API int add(int a, int b);

#endif
```

Define `MATHLIBRARY_BUILD` only when building the DLL target; consumers omit it so they get `dllimport`. *(Note: `extern "C"` avoids C++ name mangling for `GetProcAddress` / `QLibrary::resolve`; exporting C++ classes across DLL boundaries requires matching ABI, compiler version, and runtime libraries.)*

### 5. Run-time loading via Windows API
1. `HMODULE library = LoadLibraryA("MathLibrary.dll");` (check for `nullptr`)
2. `auto add = reinterpret_cast<AddFunction>(GetProcAddress(library, "add"));` (check for `nullptr`; signature and calling convention must match!)
3. Call `add(10, 20)`.
4. `FreeLibrary(library);` (never call the function pointer after unloading).

### 6. Cross-platform dynamic loading with `QLibrary`
```cpp
#include <QLibrary>
#include <QDebug>

using AddFunction = int (*)(int, int);

int main() {
    QLibrary library("MathLibrary");
    if (!library.load()) {
        qDebug() << library.errorString();
        return 1;
    }

    auto add = reinterpret_cast<AddFunction>(library.resolve("add"));
    if (add == nullptr) {
        qDebug() << library.errorString();
        return 1;
    }

    qDebug() << add(10, 20);
    return 0;
}
```

### 7. What is a plugin?
A **plugin** is a separately built module implementing an **agreed interface**—the host depends on the abstract interface, not on concrete plugin implementations.

### 8. Qt plugin architecture (`QPluginLoader`)
Reference files: [lesson32_qt_plugin_arch/](examples/lesson32_qt_plugin_arch/)

1. **Interface (`IMonitorPlugin.h`):** Pure virtual methods + `#define MonitorPlugin_iid "..."` + `Q_DECLARE_INTERFACE(IMonitorPlugin, MonitorPlugin_iid)`.
2. **Plugin implementation (`CpuPlugin.h` / `CpuPlugin.cpp`):** Inherits `QObject` and `IMonitorPlugin`, using:

| Macro | Purpose |
|---|---|
| `Q_OBJECT` | Enables Qt meta-object features |
| `Q_PLUGIN_METADATA(IID ...)` | Embeds plugin metadata |
| `Q_INTERFACES(IMonitorPlugin)` | Registers implemented interfaces with Qt's meta-object system |

3. **Host loader (`QPluginLoader`):**
   ```cpp
   QPluginLoader loader("plugins/CpuPlugin.dll");
   QObject *pluginObject = loader.instance();
   if (auto *plugin = qobject_cast<IMonitorPlugin *>(pluginObject)) {
       plugin->startMonitoring();
   }
   ```
   A production plugin setup requires separate CMake targets, plugin output directories, and matching Qt versions/ABIs.

### 9. DLL vs. plugin

| DLL | Plugin |
|---|---|
| A dynamic library binary | A module implementing an app's plugin contract |
| Can export ordinary functions | Implements an agreed interface (`Q_DECLARE_INTERFACE`) |
| Loaded via OS loader / `QLibrary` | Discovered & loaded via plugin mechanism (`QPluginLoader`) |

### 10. System Monitor target architecture
```text
QtSystemMonitor/
├── MainApplication/   (main.cpp, MainWindow.h/.cpp)
├── Interfaces/        (IMonitorPlugin.h)
├── Plugins/           (CpuPlugin/, DiskPlugin/, NetworkPlugin/)
└── CMakeLists.txt
```

### 11. Practice exercises
Starter file: [lesson32_interfaces_practice.cpp](exercises/lesson32_interfaces_practice.cpp)

- **Exercise A:** Explain `LoadLibraryA()`, `GetProcAddress()`, and `FreeLibrary()` in your own words.
- **Exercise B:** Define an abstract `IDevice` interface (`deviceName() const = 0`) and implement `CpuDevice` and `DiskDevice`.
- **Exercise C:** Explain why the host application depends on `IDevice` rather than concrete `CpuPlugin` / `DiskPlugin` types.

### 12. Lesson recap

| Concept | Meaning |
|---|---|
| `LoadLibrary` / `GetProcAddress` / `FreeLibrary` | Windows runtime DLL load, lookup, and release |
| `__declspec(dllexport)` / `dllimport` | Export/import symbols across Windows DLL boundaries |
| `QLibrary` | Cross-platform Qt dynamic library loader |
| `QPluginLoader` / `Q_DECLARE_INTERFACE` / `Q_PLUGIN_METADATA` / `Q_INTERFACES` | Qt's interface-driven plugin loading system |

**Next up:** Lesson 33: Qt's Object Model — `QObject`, Parent-Child Ownership, and the Meta-Object System (continued in [B1 — QObject](../../PART_B_Intermediate/B1_QObject/reading.md)).

---

## Connect it
Ask yourself:
1. Which C++ or Qt concept does this build on?
2. What real application would need this?
3. When would this approach be unnecessary or risky?
4. Which similar concept could be confused with it?

## Test it
Answer the checkpoint questions without looking at the reading. Do not reveal solutions to yourself until you have attempted all questions.
