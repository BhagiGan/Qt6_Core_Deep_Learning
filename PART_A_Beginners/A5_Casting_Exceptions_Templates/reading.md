# A5 Casting Exceptions Templates

## Lesson 20: Type Casting in C++

*(Continuing from [A4 — Classes and Signals/Slots](../A4_Classes_and_Signals_Slots/reading.md))*

### 1. The problem: Combining and converting different types
Mixing types (such as `int salary = 50000; double taxRate = 0.18;`) relies on conversions. We need to understand how C++ converts between types and when conversions can silently lose information.

### 2. Implicit type conversion & narrowing
C++ converts compatible types automatically (**implicit conversion**):

```cpp
int age = 25;
double result = age; // 25.0 (preserves value)

double price = 99.99;
int wholePrice = price; // 99 (fractional part discarded, NOT rounded!)
```

A **narrowing conversion** converts to a type that may not represent the original value or precision:

| Conversion | Typical result |
|---|---|
| `int` → `double` | Preserves the integer value |
| `double` → `int` | Fractional part is discarded |
| Larger integer → smaller integer | May lose information |
| Negative integer → unsigned integer | May wrap to a very large value |

### 3. Integer division trap
```cpp
int a = 5;
int b = 2;

double bad = a / b;                       // 2.0 (integer division happens first!)
double good = static_cast<double>(a) / b; // 2.5 (floating-point division)
```

Converting at least one operand to `double` *before* `/` ensures floating-point division.

### 4. Explicit casting in modern C++
Instead of old C-style casts (`(int)price`), modern C++ provides four named casts so intent is clear and compiler-checked:

### 5. `static_cast` — ordinary, intentional conversions
Used for everyday arithmetic and related-type conversions:

```cpp
double price = 99.99;
int wholePrice = static_cast<int>(price); // 99

int totalMarks = 450;
int subjects = 5;
double average = static_cast<double>(totalMarks) / subjects; // 90.0
```

`static_cast` makes intent explicit, though you are still responsible for any loss of range or precision.

### 6. `dynamic_cast` — runtime-checked downcasting
Safely checks a polymorphic object's actual runtime derived type (requires at least one `virtual` function on the base class):

```cpp
class Animal {
public:
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void bark() { std::cout << "Woof!\n"; }
};

Animal* animal = new Dog();
Dog* dog = dynamic_cast<Dog*>(animal);
if (dog != nullptr) {
    dog->bark(); // Woof!
}
```

- Failed **pointer** `dynamic_cast` returns `nullptr`.
- Failed **reference** `dynamic_cast` throws `std::bad_cast`.
- Prefer good polymorphic design over frequent downcasting.

### 7. `const_cast` — adding or removing `const`
Changes `const`/`volatile` qualification on pointers or references.
- **Valid:** removing `const` when the underlying object was originally **non-const**.
- **Undefined behavior:** modifying an object originally declared `const`:

```cpp
const int age = 25;
int* ptr = const_cast<int*>(&age);
// *ptr = 30; // Undefined behavior! `age` was originally const.

int mutableAge = 25;
const int* readOnly = &mutableAge;
int* writable = const_cast<int*>(readOnly);
*writable = 30; // Valid: `mutableAge` is non-const
```

Use `const_cast` sparingly.

### 8. `reinterpret_cast` — low-level bit/pointer reinterpretation
Reinterprets pointer/address representations at a low level (for hardware/binary/systems programming):

```cpp
int number = 65;
int* ptr = &number;
char* charPtr = reinterpret_cast<char*>(ptr);
```

Does **not** convert values—accessing memory through incompatible types can violate C++ aliasing rules and cause undefined behavior. Avoid in ordinary application code.

### 9. Comparing the four casts

| Cast | Role |
|---|---|
| `static_cast` | Ordinary intentional conversions (arithmetic, related types) |
| `dynamic_cast` | Runtime-checked conversions in polymorphic hierarchies |
| `const_cast` | Add/remove `const` or `volatile` (use sparingly) |
| `reinterpret_cast` | Low-level bit/pointer reinterpretation (avoid unless needed) |

### 10. Type conversion in Qt (`QString`)
Text like `"25"` is not a number—convert explicitly and **validate** with `bool ok`:

```cpp
#include <QString>
#include <iostream>

int main() {
    QString salaryText = "50000.75";
    bool ok = false;

    double salary = salaryText.toDouble(&ok);
    if (ok) {
        double tax = salary * 0.18;
        QString result = QString::number(tax);
        std::cout << result.toStdString() << '\n';
    } else {
        std::cout << "Invalid salary input\n";
    }
    return 0;
}
```

Passing `&ok` to `toInt(&ok)` / `toDouble(&ok)` distinguishes a valid `"0"` from a failed conversion (which returns `0` with `ok == false`).

### 11. Practice exercises
Example file: [lesson20_type_casting.cpp](examples/lesson20_type_casting.cpp)
Starter file: [lesson20_type_casting_practice.cpp](exercises/lesson20_type_casting_practice.cpp)

1. Convert an `int` to a `double` via implicit conversion.
2. Convert `99.99` to `int` using `static_cast`.
3. Compute the average of `7` and `2` accurately as `4.5`.
4. Demonstrate an unexpected integer-division truncation bug and its fix.
5. Create a polymorphic base/derived class pair and experiment with `dynamic_cast` (both success and failure).
6. In a Qt target, test `QString::toInt(&ok)` on `"123"` and `"hello"`.

### 12. Lesson recap

| Concept | Remember |
|---|---|
| Implicit conversion | Compiler converts compatible types automatically |
| Explicit conversion | Programmer requests conversion |
| `static_cast` | Ordinary intentional conversions |
| `dynamic_cast` | Runtime-checked polymorphic conversions |
| `const_cast` | Changes `const` qualification |
| `reinterpret_cast` | Low-level pointer/bit reinterpretation |
| `QString::toInt(&ok)` / `toDouble(&ok)` | Validated text-to-number conversion in Qt |
| `QString::number()` | Number-to-`QString` conversion in Qt |

**Next up:** Lesson 21: Exception Handling in C++ — handling runtime errors cleanly without abrupt program termination.

---

## Lesson 21: Exception Handling in C++

### 1. The problem: Unexpected failures deep in the call stack
Simple `if` checks work well for expected local validation (`if (withdrawal > balance)`). When an unexpected failure occurs deep inside a helper function (unopenable file, failed database operation, broken invariant), the code that *detects* the error often isn't the code that knows how to *handle* or report it.

### 2. What is an exception?
An **exception** interrupts normal sequential execution when an operation cannot complete, transferring control outward to a suitable handler.

### 3. `try`, `throw`, and `catch`

| Keyword | Purpose |
|---|---|
| `try` | Marks a block of code where exceptions may occur |
| `throw` | Reports an exception (jumps out of the current `try` block) |
| `catch` | Handles a thrown exception of a matching type |

```cpp
#include <iostream>

int main() {
    try {
        int age = -5;
        if (age < 0) {
            throw age; // exits try block immediately
        }
        std::cout << "Valid age\n";
    } catch (int error) {
        std::cout << "Invalid age: " << error << '\n';
    }
    return 0;
}
```

### 4. When no exception is thrown
If no `throw` executes, the `try` block finishes normally and all `catch` blocks are skipped.

### 5. Multiple `catch` handlers
You can attach multiple `catch` blocks for different exception types (`int`, `double`, `const std::string&`, etc.)—C++ selects the first matching handler.

### 6. Throwing from another function
```cpp
#include <iostream>
#include <stdexcept>

void withdraw(int balance, int amount) {
    if (amount > balance) {
        throw std::runtime_error("Insufficient balance");
    }
    std::cout << "Withdrawal successful\n";
}

int main() {
    try {
        withdraw(2000, 5000);
    } catch (const std::runtime_error& error) {
        std::cout << "Transaction failed: " << error.what() << '\n';
    }
    return 0;
}
```

### 7. Stack unwinding and RAII
When a function throws without catching locally, C++ exits active frames outward along the call stack until a matching `catch` is found (**stack unwinding**).
- **Automatic local objects** have their destructors called automatically during stack unwinding—this is why **RAII** (smart pointers, `std::ifstream`, `std::string`) prevents leaks even when exceptions occur.
- Raw `new` allocations are **not** automatically freed if an exception unwinds past them.

### 8. Standard exception classes (`<stdexcept>`)

| Exception | Meaning |
|---|---|
| `std::exception` | Base class for standard exceptions |
| `std::runtime_error` | Runtime failure |
| `std::invalid_argument` | Invalid function argument (e.g. zero divisor) |
| `std::out_of_range` | Access outside allowed bounds |
| `std::logic_error` | Program logic error |

Catch standard exceptions by `const&` and inspect `.what()`.

### 9. Catch-all handler (`catch (...)`)
Place `catch (...)` **last** (after specific handlers) to catch any exception type not matched earlier:

```cpp
try {
    // ...
} catch (const std::invalid_argument& error) {
    std::cout << error.what() << '\n';
} catch (const std::runtime_error& error) {
    std::cout << error.what() << '\n';
} catch (...) {
    std::cout << "Unknown exception occurred\n";
}
```

### 10. Uncaught exceptions
If an exception escapes `main()` with no matching handler, C++ calls `std::terminate()`, ending the program abnormally.

### 11. Exceptions vs. ordinary error checking

| Situation | Common approach |
|---|---|
| Normal input validation | `if` / `else` |
| Expected alternative outcome | Return a status or result |
| Exceptional failure | Exception (where supported by the design) |
| Recoverable file / DB failure | Error result or exception depending on API |

### 12. Connection to Qt
Most Qt APIs report errors via return values, status flags, signals, or error objects rather than throwing exceptions (for example, `if (!file.open(QIODevice::ReadOnly)) { qDebug() << file.errorString(); }`).

**Qt threading rule:** Never let an exception escape a worker thread's execution boundary—catch it inside the worker and communicate the failure to the main thread via a signal.

### 13. Complete example — Banking application
See [lesson21_exceptions_banking.cpp](examples/lesson21_exceptions_banking.cpp):

```cpp
#include <iostream>
#include <stdexcept>

class BankAccount {
private:
    double balance;

public:
    explicit BankAccount(double initialBalance) : balance(initialBalance) {
        if (initialBalance < 0) {
            throw std::invalid_argument("Initial balance cannot be negative");
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            throw std::invalid_argument("Withdrawal amount must be positive");
        }
        if (amount > balance) {
            throw std::runtime_error("Insufficient balance");
        }
        balance -= amount;
        std::cout << "Withdrawal successful\n";
    }

    void displayBalance() const {
        std::cout << "Balance: " << balance << '\n';
    }
};

int main() {
    try {
        BankAccount account(2000);
        account.withdraw(5000);
        account.displayBalance();
    } catch (const std::invalid_argument& error) {
        std::cout << "Invalid input: " << error.what() << '\n';
    } catch (const std::runtime_error& error) {
        std::cout << "Transaction failed: " << error.what() << '\n';
    }
    return 0;
}
```

### 14. Practice exercises
Starter file: [lesson21_exceptions_practice.cpp](exercises/lesson21_exceptions_practice.cpp)

1. Write a `divide` function throwing `std::invalid_argument` when the divisor is `0`.
2. Write an age-validation function throwing an exception for negative ages.
3. Throw an exception from a nested function call and catch it in `main()`.
4. Construct a class with constructor/destructor messages before throwing, and observe destruction order during stack unwinding.
5. Build a `BankAccount` rejecting negative deposits and withdrawals exceeding balance.
6. Combine multiple `catch` blocks with a final `catch (...)`.

### 15. Lesson recap

| Concept | Purpose |
|---|---|
| `try` / `throw` / `catch` | Protect block, signal failure, handle exception |
| `std::runtime_error` / `std::invalid_argument` | Standard descriptive exception types |
| Stack unwinding | Walks outward through frames while destroying automatic locals |
| `catch (...)` | Final fallback handler for any exception type |

**Next up:** Lesson 22: Inheritance in C++ (filed in [A4 — Classes and Signals/Slots](../A4_Classes_and_Signals_Slots/reading.md)).

---

## Lesson 26: Templates in C++

*(Continuing from [Lesson 25 — Operator Overloading](../A4_Classes_and_Signals_Slots/reading.md))*

### 1. The problem: Repeating identical logic per type
Writing separate `getMax(int, int)`, `getMax(double, double)`, and `getMax(char, char)` overloads duplicates identical logic whenever only the data type changes.

### 2. Function templates
A **template** is a compile-time blueprint that lets the compiler generate typed versions automatically:

```cpp
#include <iostream>

template <typename T>
T getMax(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    std::cout << getMax(10, 20) << '\n';     // 20
    std::cout << getMax(2.5, 3.5) << '\n';   // 3.5
    std::cout << getMax('A', 'Z') << '\n';   // Z
    return 0;
}
```

### 3. Syntax & template argument deduction

| Part | Meaning |
|---|---|
| `template` | Declares a template |
| `typename T` | Type placeholder parameter |
| `T getMax(T a, T b)` | Parameter/return types using `T` |

When you call `getMax(10, 20)`, the compiler deduces `T = int` (**template argument deduction**) and instantiates a concrete specialization at **compile time** (not runtime).

### 4. Explicit template arguments
You can also specify `T` explicitly when deduction isn't possible or when you want a specific type:

```cpp
getMax<int>(10, 20);
getMax<double>(2.5, 3.5);
```

### 5. Multiple template parameters
A single `T` cannot match mixed types like `getMax(10, 20.5)`. Use two type parameters and `auto` return-type deduction:

```cpp
template <typename T1, typename T2>
auto getMax(T1 a, T2 b) {
    return (a > b) ? a : b; // deduces common result type (double here)
}
```

### 6. Class templates
See [lesson26_templates.cpp](examples/lesson26_templates.cpp):

```cpp
template <typename T>
class Box {
private:
    T value;

public:
    explicit Box(T v) : value(v) {}
    T getValue() const { return value; }
};

Box<int> intBox(100);
Box<double> doubleBox(25.5);
Box<std::string> stringBox("Hello");
```

Each instantiation (`Box<int>`, `Box<std::string>`) produces its own concrete class specialization.

### 7. Multiple class template parameters
```cpp
template <typename T1, typename T2>
class Pair {
public:
    T1 first;
    T2 second;

    Pair(T1 a, T2 b) : first(a), second(b) {}
};

Pair<int, std::string> person(25, "Ganesh");
```

### 8. Templates in the Standard Template Library (STL)

| STL component | Purpose |
|---|---|
| `std::vector<T>` | Dynamic array |
| `std::array<T, N>` | Fixed-size array |
| `std::map<K, V>` | Key-value associative container |
| `std::set<T>` | Unique sorted values |
| `std::pair<T1, T2>` | Pair of values |
| `std::optional<T>` | Value that may be absent |

### 9. Connection to Qt
Qt's generic containers are templates following the same `Container<DataType>` pattern:
- `QList<int>`, `QList<QString>`
- `QMap<QString, int>`

### 10. Type requirements
Templates require the supplied type to support every operation used inside the template (e.g., `getMax` requires `>`). If a custom class doesn't define `>`, instantiating `getMax` with that class fails at compile time.

### 11. Practice exercises
Starter file: [lesson26_templates_practice.cpp](exercises/lesson26_templates_practice.cpp)

1. **Generic addition:** Write `add(T a, T b)` and test it with `int`, `double`, and `std::string`.
2. **Generic `Storage<T>`:** Store a value of type `T` with constructor + getter for `int`, `double`, and `std::string`.
3. **Two types:** Create a `Pair<T1, T2>` storing an `int` employee ID and `std::string` name.
4. **Design reflection:** Explain why `std::vector<T>` beats separate `IntVector` / `DoubleVector` / `StringVector` classes.

### 12. Lesson recap

| Concept | Meaning |
|---|---|
| Template | Compile-time blueprint for generic code |
| Function / Class template | Generic function or class |
| `typename T` | Type placeholder parameter |
| Deduction & instantiation | Compiler infers `T` and generates concrete specialization |
| Multiple parameters | Supports distinct types in one template |
| STL / Qt containers | Generic collections built with templates |

**Next up:** Lesson 27: Namespaces in C++ — why C++ uses `std::` and Qt uses `Qt::`, preventing name collisions in large projects.

---

## Lesson 27: Namespaces in C++

### 1. The problem: Naming conflicts
If two modules in a large project both define `void display()` in the global namespace with identical signatures, the compiler/linker hits a naming conflict.

### 2. What is a namespace?
A **namespace** is a named scope that groups related identifiers so identical names don't collide:

```cpp
#include <iostream>

namespace Employee {
    void display() { std::cout << "Employee details\n"; }
}

namespace Product {
    void display() { std::cout << "Product details\n"; }
}

int main() {
    Employee::display();
    Product::display();
    return 0;
}
```

### 3. The scope resolution operator (`::`)
`Employee::display()` and `std::cout` use `::` to specify which namespace scope an identifier belongs to.

### 4. Why C++ uses `std`
Putting standard library names inside `std` keeps names like `std::vector`, `std::string`, and `std::cout` separate from your own project identifiers (`Employee` vs. `Company::Employee`).

### 5. `using namespace std;` vs. explicit qualification
- `using namespace std;` brings every name from `std` into unqualified lookup in that scope—convenient in tiny snippets, but risky in headers or large projects where collisions (`count`, `distance`, etc.) can cause ambiguity.
- **Recommended practice:** Prefer explicit `std::cout` / `std::string` (or a narrow local using-declaration like `using std::cout;` inside a small scope).

### 6. Nested namespaces (and C++17 shorthand)
Large apps group modules hierarchically:

```cpp
namespace Company::Employee {
    void display() { std::cout << "Employee module\n"; }
}

namespace Company::Database {
    void connect() { std::cout << "Database connected\n"; }
}
```

C++17's `namespace A::B` is equivalent to nesting `namespace A { namespace B { ... } }`.

### 7. Splitting a namespace across multiple files
Multiple `.cpp` / `.h` files can reopen and contribute to the same `Company` namespace—namespaces organize logical scope, not physical files.

### 8. Namespace aliases
Shorten deeply nested namespaces with an alias:

```cpp
namespace EmployeeModule = Company::Employee::Management;
EmployeeModule::display();
```

### 9. Connection to Qt
Qt organizes framework constants, enums, and flags under `Qt::` (`Qt::Horizontal`, `Qt::AlignCenter`, `Qt::Alignment`, `Qt::ConnectionType`). You can also organize your own Qt app modules (such as Qt System Monitor) into namespaces like `MyApp::System`, `MyApp::Network`, `MyApp::Storage`, and `MyApp::UI`.

### 10. Namespace vs. `class`

| Feature | Namespace | Class |
|---|---|---|
| Main purpose | Organize names | Define object types and behavior |
| Can create objects? | No | Yes |
| Can contain functions/variables? | Yes | Yes |
| Class-style `private`/`protected`? | No | Yes |
| Supports inheritance? | No | Yes |

**Remember:** A namespace organizes names; a class defines a type.

### 11. Practice exercises
Example file: [lesson27_namespaces.cpp](examples/lesson27_namespaces.cpp)
Starter file: [lesson27_namespaces_practice.cpp](exercises/lesson27_namespaces_practice.cpp)

1. **Naming conflicts:** Create `Student` and `Teacher` namespaces each containing `display()`, and call both from `main()`.
2. **Nested namespaces:** Create `namespace Company::HR` with `addEmployee()` and `removeEmployee()`, and call both via `::`.
3. **Namespace alias:** Create a long nested namespace, alias it, and call a function through the alias.
4. **Architecture reflection:** Outline how you would structure System monitoring, Database, Network, and UI modules in a Qt desktop app using namespaces.

### 12. Lesson recap

| Concept | Meaning |
|---|---|
| Namespace | Named scope for organizing identifiers |
| `std` | C++ standard library namespace |
| `::` | Scope resolution operator |
| `using namespace` | Imports namespace names for unqualified lookup |
| Nested namespace | Hierarchical module grouping (`A::B`) |
| Namespace alias | Short alternative name for a namespace |

**Next up:** Lesson 28: Header Files, Source Files, and the Compilation Process — separating `.h` and `.cpp`, compiler vs. linker, and header guards / `#pragma once` (also see [compile_run_debug.md](../../00_Setup_and_Learning_Guide/compile_run_debug.md)).

---

## Lesson 28: Header Files, Source Files, and the Compilation Process

### 1. The problem: One file doesn't scale
Putting `main()`, domain classes, UI classes, database logic, and networking into a single `.cpp` file makes navigating, changing, and reusing code hard. C++ splits code across:
- **Header files (`.h` / `.hpp`):** declarations and interfaces (what exists).
- **Source files (`.cpp`):** definitions and implementations (how it works).

### 2. Declaration vs. definition
- **Declaration** (tells the compiler a name/signature exists—the "menu"):
  ```cpp
  int add(int a, int b);
  ```
- **Definition** (provides the actual implementation—the "kitchen"):
  ```cpp
  int add(int a, int b) {
      return a + b;
  }
  ```

The compiler needs **declarations** to check calls; the linker later connects calls to their **definitions**.

### 3. Header files & header guards
See [lesson28_calculator_project/Calculator.h](examples/lesson28_calculator_project/Calculator.h):

```cpp
#ifndef CALCULATOR_H
#define CALCULATOR_H

class Calculator {
public:
    int add(int a, int b) const;
};

#endif
```

- **Header guards** (`#ifndef` / `#define` / `#endif`) prevent duplicate declarations if the same header is included multiple times (directly or indirectly) within one translation unit.
- `#pragma once` achieves the same practical protection on modern compilers (non-standard, widely supported; traditional `#ifndef` guards remain standard-portable).

### 4. Implementation in `.cpp`
See [lesson28_calculator_project/Calculator.cpp](examples/lesson28_calculator_project/Calculator.cpp):

```cpp
#include "Calculator.h"

int Calculator::add(int a, int b) const {
    return a + b;
}
```

- `#include "Calculator.h"` brings the class declaration into this `.cpp` file.
- `Calculator::add` binds the definition to `Calculator` (and the trailing `const` must match the declaration).

### 5. Using the class in `main.cpp`
See [lesson28_calculator_project/main.cpp](examples/lesson28_calculator_project/main.cpp):

```cpp
#include <iostream>
#include "Calculator.h"

int main() {
    Calculator calc;
    int result = calc.add(10, 20);
    std::cout << "Result: " << result << '\n'; // 30
    return 0;
}
```

`main.cpp` includes `Calculator.h`, **never** `Calculator.cpp`.

### 6. The C++ build pipeline
1. **Preprocessor:** Expands `#include`, `#define`, and conditional directives to produce a **translation unit** per `.cpp` file (`#include` does *not* compile another `.cpp` file).
2. **Compiler:** Compiles each `.cpp` translation unit independently into an object file (`main.cpp` → `main.obj`, `Calculator.cpp` → `Calculator.obj` on Windows/MSVC).
3. **Linker:** Combines object files and libraries, resolving cross-file calls (connecting `calc.add` in `main.obj` to `Calculator::add` in `Calculator.obj`) into the final executable.

### 7. Compiler errors vs. linker errors

| Error stage | Typical symptom | First thing to inspect |
|---|---|---|
| Compiler error | Unknown identifier, type mismatch, syntax error | Declarations, types, syntax, `#include`s |
| Linker error | `LNK2019` unresolved external / `LNK2005` already defined | Missing implementation, `.cpp` missing from build, duplicate definitions |

### 8. One Definition Rule (ODR) & headers
Putting a non-`inline` free-function definition directly in a `.h` included by two `.cpp` files causes multiple-definition linker errors.
- Keep ordinary function definitions in **one `.cpp` file**.
- Exceptions that belong in headers: `inline` functions (allows identical definitions across translation units under ODR) and **templates** (definitions must be visible at instantiation sites).

### 9. Qt project structure & `moc`
A Qt Widgets project follows the same split (`mainwindow.h`, `mainwindow.cpp`, `main.cpp`, `CMakeLists.txt`). Classes with `Q_OBJECT` are additionally processed by Qt's Meta-Object Compiler (`moc`) for signals, slots, and properties.

### 10. Where CMake fits
See [lesson28_calculator_project/CMakeLists.txt](examples/lesson28_calculator_project/CMakeLists.txt) (and [cmake_basics.md](../../00_Setup_and_Learning_Guide/cmake_basics.md)):

```cmake
cmake_minimum_required(VERSION 3.16)
project(CalculatorProject LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
add_executable(CalculatorProject main.cpp Calculator.cpp)
```

`#include` supplies declarations to the compiler; CMake tells the build system which `.cpp` source files belong to the target.

### 11. Practice exercise — build a multi-file project
Starter folder: [lesson28_calculator_exercise/](exercises/lesson28_calculator_exercise/)

1. Start from `Calculator.h`, `Calculator.cpp`, `main.cpp`, and `CMakeLists.txt`.
2. Add `subtract`, `multiply`, and `divide` (with explicit divide-by-zero handling).
3. Build and run, then deliberately:
   - Remove `Calculator.cpp` from `CMakeLists.txt` to observe a **linker error**, then restore it.
   - Call a nonexistent `calc.square(5)` to observe a **compiler error**, then remove it.

### 12. Lesson recap

| Concept | What it solves |
|---|---|
| `.h` / `.cpp` | Separates interface declarations from implementation definitions |
| Header guard / `#pragma once` | Prevents repeated header processing in a translation unit |
| Preprocessor / Compiler / Linker | Expands directives → compiles translation units → links object files |
| CMake | Lists target `.cpp` sources and build configuration |

**Next up:** Lesson 29: Preprocessor, Macros, `#define`, `#ifdef`, and `#if` — what happens behind `#` directives and why Qt projects use them heavily.

---

## Lesson 29: Preprocessor, Macros, `#define`, `#ifdef`, and `#if`

### 1. The problem: Changing code before compilation
Desktop apps often need debug-only diagnostics, release-only behavior, platform-specific code (Windows vs. Linux), and feature flags. Editing source files by hand between configurations is error-prone—the **preprocessor** handles conditional inclusion and substitution before compilation starts.

### 2. What is the preprocessor?
The preprocessor handles directives starting with `#` (`#include`, `#define`, `#ifdef`, etc.) before the compiler sees ordinary C++ statements. Directives are **not** C++ statements and do not end with `;`.

### 3. `#define` macros vs. `constexpr`
```cpp
#define TAX_RATE 1.18          // Preprocessor text substitution
constexpr double taxRate = 1.18; // Typed, scoped C++ constant (preferred)
```

| Feature | `#define` | `constexpr` |
|---|---|---|
| Processed by | Preprocessor | Compiler |
| Has a C++ type | No | Yes |
| Follows scope rules | No | Yes |
| Suitable for constants | Usually avoid | Preferred |

### 4. Function-like macros & pitfalls
```cpp
#define SQUARE(x) ((x) * (x))
```
Without outer/inner parentheses, `SQUARE(2 + 3)` expands to `2 + 3 * 2 + 3` (`11`, not `25`). Even with parentheses, arguments with side effects like `SQUARE(i++)` evaluate `i++` twice! Prefer typed `constexpr` functions:

```cpp
constexpr int square(int x) {
    return x * x;
}
```

### 5. Conditional compilation (`#ifdef` / `#ifndef`)

| Directive | Meaning |
|---|---|
| `#ifdef X` | Include block if `X` is defined |
| `#ifndef X` | Include block if `X` is not defined |
| `#endif` | Close conditional block |

### 6. `#if`, `#elif`, and `#else`
Use `#if` when checking a macro's **numeric value** (whereas `#ifdef` only checks whether the macro exists):

```cpp
#define APP_VERSION 2

#if APP_VERSION == 1
    // Version 1 code
#elif APP_VERSION == 2
    // Version 2 code
#else
    // Other version code
#endif
```

### 7. Platform-specific code (`_WIN32` vs. `__linux__`)
Compilers automatically define platform macros so a single codebase can compile platform-appropriate code:

```cpp
#ifdef _WIN32
    // Windows-specific code (including 64-bit Windows)
#elif defined(__linux__)
    // Linux-specific code
#endif
```

### 8. Why Qt uses macros (`Q_OBJECT`)
In Qt, `Q_OBJECT` inside a class body marks the class for Qt's **Meta-Object Compiler (`moc`)**, which generates C++ code supporting signals and slots, properties, and runtime meta-object introspection.

### 9. Practice exercise
Example / starter files: [lesson29_preprocessor.cpp](examples/lesson29_preprocessor.cpp), [lesson29_preprocessor_practice.cpp](exercises/lesson29_preprocessor_practice.cpp)

Experiment with `#define DEBUG_MODE` and `#define APP_VERSION 2` by:
1. Removing `DEBUG_MODE`.
2. Changing `APP_VERSION` to `1`, then `5`.
3. Switching `#ifdef DEBUG_MODE` to `#ifndef DEBUG_MODE`.

### 10. Lesson recap

| Directive | Purpose |
|---|---|
| `#include` | Inserts another file's contents |
| `#define` / `#undef` | Defines or removes a macro |
| `#ifdef` / `#ifndef` | Checks whether a macro is / is not defined |
| `#if` / `#elif` / `#else` / `#endif` | Conditional compilation by value/expression |

For ordinary constants and small utilities, prefer `constexpr` and functions over macros.

**Next up:** Lesson 30: Build Systems, CMake, and How Qt Projects Are Built (connecting headers, sources, compilation, and linking to Qt Creator/Windows workflows).

---

## Lesson 30: Build Systems, CMake, and How Qt Projects Are Built

### 1. The problem: Coordinating dozens of files and dependencies
Manually invoking compiler and linker commands for 50 `.cpp` files—tracking include paths, Qt modules, C++ standard flags, and which files changed—doesn't scale.

### 2. What is a build system?
- **CMake (build generator / configurator):** Reads `CMakeLists.txt` and generates native build instructions (e.g., Ninja or MSBuild/Visual Studio files).
- **Native build tool (Ninja, MSBuild):** Executes the actual compiler and linker commands to produce executables and libraries.

### 3. Anatomy of `CMakeLists.txt`
```cmake
cmake_minimum_required(VERSION 3.16)
project(CalculatorProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(CalculatorProject
    main.cpp
    Calculator.cpp
)
```

- `cmake_minimum_required(...)` — prevents accidentally relying on features from newer CMake versions.
- `project(...)` — names the project and enables languages (`CXX`).
- `set(CMAKE_CXX_STANDARD 17)` + `CMAKE_CXX_STANDARD_REQUIRED ON` — enforces C++17 features (like `std::optional` or `inline static`).
- `add_executable(...)` — declares an executable target from `.cpp` translation units (headers are found via `#include`, though listing them is optional for IDE organization).

### 4. End-to-end build pipeline
1. Write `.h` and `.cpp` source files.
2. CMake reads `CMakeLists.txt` and generates native build files (`build/`).
3. Native build tool runs preprocessor + compiler per `.cpp` file.
4. Linker combines object files and libraries into `CalculatorProject.exe`.

### 5. Connecting CMake to Qt 6

| Qt module | Provides |
|---|---|
| `Qt6::Core` | `QObject`, signals/slots, containers, event loop |
| `Qt6::Gui` | Windowing/graphics primitives |
| `Qt6::Widgets` | Desktop widgets, layouts, buttons |
| `Qt6::Network` | Networking (`QTcpSocket`, `QNetworkAccessManager`) |
| `Qt6::Sql` | SQL database drivers and queries |

Typical Qt 6 Widgets `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.16)
project(MyQtApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(MyQtApp
    main.cpp
    MainWindow.h
    MainWindow.cpp
)

target_link_libraries(MyQtApp PRIVATE Qt6::Widgets)
```

- `find_package(Qt6 REQUIRED COMPONENTS Widgets)` locates Qt 6 headers and libraries.
- `qt_standard_project_setup()` configures Qt tooling such as `moc` for `Q_OBJECT`.
- `qt_add_executable(...)` defines the Qt application target.
- `target_link_libraries(... PRIVATE Qt6::Widgets)` links the required Qt module without leaking it transitively as a public dependency.

### 6. CMake targets (executables & libraries)
Everything CMake builds (`qt_add_executable`, `add_library`) is a **target**:

```cmake
add_library(MathLibrary Calculator.cpp)
target_link_libraries(MyQtApp PRIVATE MathLibrary)
```

### 7. Build directory (`build/`) & configurations
Keep generated artifacts out of the source tree in a separate `build/` folder (`build-debug/`, `build-release/`):
- **Debug:** debug symbols, unoptimized code, easier stepping/diagnostics.
- **Release:** compiler optimizations enabled for distribution.

### 8. Qt Creator & terminal workflow
Qt Creator reads `CMakeLists.txt`, lets you pick a compiler kit and Debug/Release configuration, configures CMake, and drives builds/debugging.

### 9. Practice exercise — configure & build from the CLI
Use the multi-file Calculator project in [lesson28_calculator_project/](examples/lesson28_calculator_project/) (or your extended solution in [lesson28_calculator_exercise/](exercises/lesson28_calculator_exercise/)) and run:

```bash
cmake -S . -B build
cmake --build build
```

If CMake reports a missing compiler/generator, verify your toolchain environment (see [environment_setup.md](../../00_Setup_and_Learning_Guide/environment_setup.md)).

### 10. Lesson recap

| Question | Answer |
|---|---|
| Is CMake a compiler or linker? | No—it configures and generates native build files |
| What does `CMakeLists.txt` describe? | Targets, source files, language standard, and dependencies |
| `add_executable()` / `add_library()` | Defines an executable or library target |
| `find_package()` | Locates external dependencies such as Qt 6 |
| `target_link_libraries()` | Links required libraries/modules to a target |
| `build/` directory | Isolates generated build files from source code |

**Next up:** Lesson 31: Static Libraries vs. Dynamic Libraries — packaging reusable C++ modules (`.lib`/`.a` vs. `.dll`/`.so`), linking, loading, and how Qt uses libraries (connects to [C3 — Libraries and Plugins](../../PART_C_Advanced/C3_Libraries_and_Plugins/reading.md)).

---

## Connect it
Ask yourself:
1. Which C++ or Qt concept does this build on?
2. What real application would need this?
3. When would this approach be unnecessary or risky?
4. Which similar concept could be confused with it?

## Test it
Answer the checkpoint questions without looking at the reading. Do not reveal solutions to yourself until you have attempted all questions.
