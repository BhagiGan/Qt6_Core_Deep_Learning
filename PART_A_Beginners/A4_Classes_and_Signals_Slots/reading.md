# A4 Classes and Signals Slots

## Lesson 16: `struct` and `class` — Organizing Data and Behavior

*(Continuing from [A3 — Functions, Scope & Pointers](../A3_Functions_Scope_Pointers/reading.md))*

### 1. The problem: Related information is scattered
Managing 1,000 employees with separate variables (`employee1Name`, `employee1Age`, `employee1Salary`, ...) scatters related state, makes passing employee records to functions cumbersome, and makes adding fields error-prone.

**Solution:** Define custom user-defined types with `struct` and `class`.

### 2. What is a `struct`?
A `struct` groups related **data members** into a single blueprint type:

```cpp
#include <string>

struct Employee {
    std::string name;
    int age;
    double salary;
};
```

Defining `struct Employee` defines the type—it does not create an object until you instantiate one.

### 3. Creating objects & accessing members (`.`)
```cpp
#include <iostream>
#include <string>

struct Employee {
    std::string name;
    int age;
    double salary;
};

int main() {
    Employee employee1;
    employee1.name = "Ganesh";
    employee1.age = 25;
    employee1.salary = 50000;

    std::cout << employee1.name << '\n';
    std::cout << employee1.age << '\n';
    std::cout << employee1.salary << '\n';
    return 0;
}
```

### 4. Initializing structures directly
- **Aggregate initialization:**
  ```cpp
  Employee employee1 = {"Ganesh", 25, 50000};
  ```
- **Designated initializers (C++20, member order must match declaration order):**
  ```cpp
  Employee employee1{
      .name = "Ganesh",
      .age = 25,
      .salary = 50000
  };
  ```

### 5. Adding behavior: Member functions
Functions placed inside a `struct` or `class` are **member functions**, grouping data and behavior together:

```cpp
struct Employee {
    std::string name;
    int age;
    double salary;

    void display() {
        std::cout << name << '\n';
        std::cout << age << '\n';
        std::cout << salary << '\n';
    }
};
```

### 6. What is a `class`? (`public` vs. `private`)
`struct` and `class` share nearly identical capabilities; the major default difference is access control:
- **`struct`** members (and inheritance) are **`public` by default**.
- **`class`** members (and inheritance) are **`private` by default**.

- **`public:`** accessible from outside the class.
- **`private:`** accessible directly only within the class and its friends.

### 7. Why `private` access exists: Encapsulation
Allowing outside code to write `employee.salary = -50000;` breaks domain invariants. **Encapsulation** bundles data with its operations while controlling external access so objects protect their valid state.

### 8. Getters, setters, and `const` member functions
- **Setter:** modifies a `private` member through a validated interface (`setSalary`).
- **Getter:** reads a member (`getSalary() const`). The trailing `const` marks a **const member function**—promising not to modify the object's ordinary member state.

### 9. `struct` vs. `class`

| Feature | `struct` | `class` |
|---|---|---|
| Variables & member functions | Yes | Yes |
| Constructors & inheritance | Yes | Yes |
| Default member access | `public` | `private` |
| Default inheritance access | `public` | `private` |

Convention: use `struct` for simple data-oriented aggregates, and `class` when emphasizing encapsulation and invariants.

### 10. Connection to Qt
Qt widgets and core types are C++ classes (`QPushButton`, `QWidget`, `QString`). Calling `button->setText("Hello");` or `window.show();` invokes member functions on objects created from Qt classes.

### 11. Complete employee management example
See [lesson16_employee_class.cpp](examples/lesson16_employee_class.cpp):

```cpp
#include <iostream>
#include <string>

class Employee {
private:
    std::string name;
    int age = 0;
    double salary = 0;

public:
    void setDetails(const std::string& employeeName, int employeeAge, double employeeSalary) {
        if (employeeAge > 0 && employeeSalary >= 0) {
            name = employeeName;
            age = employeeAge;
            salary = employeeSalary;
        }
    }

    void displayDetails() const {
        std::cout << "Employee: " << name << '\n';
        std::cout << "Age: " << age << '\n';
        std::cout << "Salary: " << salary << '\n';
    }

    double getSalary() const {
        return salary;
    }
};

int main() {
    Employee employee1;
    employee1.setDetails("Ganesh", 25, 50000);
    employee1.displayDetails();
    return 0;
}
```

### 12. Practice exercises
Starter file: [lesson16_struct_class_practice.cpp](exercises/lesson16_struct_class_practice.cpp)

1. **Structure:** Create a `Student` struct (name, roll number, marks) and print two student objects.
2. **Member function:** Add `display()` inside `Student`.
3. **Encapsulation:** Convert `Student` to a `class` with `private` data, setters, and getters.
4. **Validation:** Reject marks below `0` or above `100`.
5. **Multiple objects:** Instantiate three `Employee` objects with different names and salaries.

### 13. Lesson recap

| Concept | Meaning |
|---|---|
| User-defined type | Custom type created by the programmer |
| `struct` | Groups data and behavior (`public` by default) |
| `class` | Groups data and behavior (`private` by default) |
| Object | Instance of a `class` or `struct` |
| Member variable / function | Data / behavior belonging to a type |
| `public` / `private` | External vs. internal access control |
| Encapsulation | Protecting and controlling object state |
| Getter / Setter | Controlled read / write accessors (`const` on getters) |

**Next up:** Lesson 17: Constructors and Destructors — ensuring objects initialize with valid data automatically and clean up resources on destruction.

---

## Lesson 17: Constructors and Destructors in C++

### 1. The problem: An object can be born incomplete
If an `Employee` object is created and we forget to assign `age` or `salary`, the object starts in an incomplete or invalid state. Objects should initialize themselves as soon as they are created.

### 2. Constructor — automatic initialization
A **constructor** is a special member function that runs automatically when an object is created:

```cpp
#include <iostream>
#include <string>

class Employee {
public:
    std::string name;
    int age;
    double salary;

    Employee() {
        name = "Unknown";
        age = 0;
        salary = 0.0;
    }
};

int main() {
    Employee employee1; // calls Employee() automatically
    std::cout << employee1.name << '\n' << employee1.age << '\n' << employee1.salary << '\n';
    return 0;
}
```

**Constructor rules:**
- Name matches the class name.
- No return type—not even `void`.
- Runs automatically upon object creation.
- A class can have multiple overloaded constructors.

### 3. Parameterized constructors
Pass arguments at creation time so each object initializes with its own values:

```cpp
Employee(std::string employeeName, int employeeAge, double employeeSalary) {
    name = employeeName;
    age = employeeAge;
    salary = employeeSalary;
}

// Usage:
Employee employee1("Ganesh", 25, 50000);
Employee employee2("Rahul", 28, 60000);
```

### 4. Member initializer lists
Assigning inside `{ ... }` first default-initializes members and then overwrites them. Prefer a **member initializer list** (`:` before `{}`) to initialize members directly (required for `const` and reference members):

```cpp
Employee(const std::string& employeeName, int employeeAge, double employeeSalary)
    : name(employeeName), age(employeeAge), salary(employeeSalary) {
}
```

**Important rule:** Members are initialized in the order they are **declared in the class**, not the order written in the initializer list.

### 5. Default & parameterized constructors together (overloading)
```cpp
class Employee {
public:
    std::string name;
    int age;
    double salary;

    Employee() : name("Unknown"), age(0), salary(0.0) {}

    Employee(const std::string& employeeName, int employeeAge, double employeeSalary)
        : name(employeeName), age(employeeAge), salary(employeeSalary) {}
};
```

**Important C++ rule:** Once you declare a parameterized constructor, the compiler does not automatically generate a default constructor. If you still want `Employee e1;` to work, write a default constructor or `Employee() = default;`.

### 6. Default member initializers
Simple defaults can be written directly at member declarations and overridden by constructors when needed:

```cpp
class Employee {
public:
    std::string name = "Unknown";
    int age = 0;
    double salary = 0.0;

    Employee() = default;
    Employee(const std::string& n, int a, double s) : name(n), age(a), salary(s) {}
};
```

### 7. Destructor — automatic cleanup
A **destructor** runs automatically when an object's lifetime ends (closing files, releasing sockets, freeing memory, etc.):

```cpp
class Employee {
public:
    Employee()  { std::cout << "Employee created\n"; }
    ~Employee() { std::cout << "Employee destroyed\n"; }
};
```

**Destructor rules:**
- Name is `~ClassName`.
- No return type and no parameters.
- Only one destructor per class.
- Executes automatically when the object's lifetime ends.

### 8. Destruction order
Local objects in the same scope are destroyed in **reverse order of construction** (if `first` is constructed before `second`, `second` is destroyed before `first`). Objects in nested scopes (`{ Employee e2; }`) are destroyed when leaving their enclosing block.

### 9. Dynamically created objects (`new` and `delete`)
When calling `delete employee;`:
1. The object's destructor runs (`~Employee()`).
2. Its allocated storage is released.

Modern C++ prefers smart pointers (such as `std::unique_ptr`) over manual `new`/`delete`.

### 10. RAII (Resource Acquisition Is Initialization)
Acquire a resource in the **constructor** and release it in the **destructor**. Cleanup becomes tied to object lifetime instead of manual cleanup at every exit path. Standard types like `std::ifstream`, `std::string`, and smart pointers already follow RAII.

### 11. Connection to Qt
```cpp
QWidget window;
QPushButton* button = new QPushButton("Click Me", &window);
```
`QPushButton`'s constructor receives `"Click Me"` and parent `&window`. Because of Qt's `QObject` parent-child ownership, `window`'s destructor destroys `button` automatically.

### 12. Complete example — `Employee` lifecycle
See [lesson17_constructors_destructors.cpp](examples/lesson17_constructors_destructors.cpp):

```cpp
#include <iostream>
#include <string>

class Employee {
private:
    std::string name;
    int age;
    double salary;

public:
    Employee() : name("Unknown"), age(0), salary(0.0) {
        std::cout << "Employee created\n";
    }

    Employee(const std::string& n, int a, double s)
        : name(n), age(a), salary(s) {
        std::cout << "Employee created: " << name << '\n';
    }

    void display() const {
        std::cout << "Name: " << name << '\n';
        std::cout << "Age: " << age << '\n';
        std::cout << "Salary: " << salary << '\n';
    }

    ~Employee() {
        std::cout << "Employee destroyed: " << name << '\n';
    }
};

int main() {
    Employee e1;
    Employee e2("Ganesh", 25, 50000);

    e1.display();
    e2.display();
    return 0;
}
```

*(Destructor `std::cout` prints are for observing object lifetime—avoid putting ordinary business logic inside destructors.)*

### 13. Practice exercises
Starter file: [lesson17_constructors_practice.cpp](exercises/lesson17_constructors_practice.cpp)

1. Create a `Student` class with a default constructor initializing `name`, `age`, and `marks`.
2. Add a parameterized constructor (using a member initializer list) accepting all three values.
3. Instantiate two `Student` objects and print messages from each constructor.
4. Add a destructor printing the student's `name` on destruction.
5. Create one `Student` inside a nested `{ ... }` scope and observe when its destructor runs.
6. Allocate a `Student` dynamically with `new`, release it with `delete`, and observe the destructor.

### 14. Lesson recap

| Concept | Purpose |
|---|---|
| Constructor | Initializes an object automatically at creation |
| Default constructor | Creates an object without supplied arguments |
| Parameterized constructor | Initializes an object from supplied arguments |
| Initializer list | Initializes members directly before constructor body |
| Constructor overloading | Multiple ways to construct an object |
| Destructor | Performs cleanup automatically when an object dies |
| RAII | Ties resource acquisition/release to object lifetime |

**Next up:** Lesson 18: The `this` Pointer and `static` Members — how an object refers to itself, how objects share class-level state, and how this appears in Qt classes.

---

## Lesson 18: The `this` Pointer and Static Members in C++

### 1. The problem: How does an object identify itself?
When a constructor or setter parameter shares a name with a class member (`name = name;`), C++ resolves both to the parameter and leaves the class member unchanged. We need a way to refer explicitly to the **current object's** member.

### 2. The `this` pointer
Every non-static member function receives an implicit pointer called `this`, pointing to the object on which the member function was called:

```cpp
class Employee {
private:
    std::string name;

public:
    Employee(std::string name) {
        this->name = name; // current object's `name` = parameter `name`
    }

    void display() const {
        std::cout << this->name << '\n';
    }
};
```

When `e1.display()` runs, `this` points to `e1`; when `e2.display()` runs, `this` points to `e2`.

### 3. `this->member` vs. `(*this).member`
`this->name` is shorthand for `(*this).name` (dereference `this`, then access `.name`).

**Rule:** You cannot use `this` inside a `static` member function because static functions do not operate on an instance.

### 4. Returning `*this` — method chaining
Returning `*this` by reference (`Employee&`) lets callers chain multiple mutating calls on the same object:

```cpp
Employee& setName(const std::string& name) {
    this->name = name;
    return *this;
}

Employee& setAge(int age) {
    this->age = age;
    return *this;
}

// Usage:
Employee e1;
e1.setName("Ganesh").setAge(25);
```

### 5. The next problem: Shared class-level data
Instance data (`name`, `age`, `salary`) belongs to each individual object. Data that belongs to the **class as a whole** (such as total employees created) should exist in one shared place rather than being duplicated in every object.

### 6. Static data members
A `static` data member is shared across all objects of the class:

```cpp
class Employee {
public:
    static int employeeCount;
};

int Employee::employeeCount = 0; // storage + definition (pre-C++17 style)
```

Access via `Employee::employeeCount` using the scope resolution operator `::`.

### 7. Counting objects automatically
Incrementing `employeeCount++` inside the constructor tracks how many `Employee` objects have been constructed—every instance updates the same shared counter.

### 8. Static member functions
A `static` member function belongs to the class rather than any object, so it can be called without creating an instance (`Employee::displayCount();`):

```cpp
static void displayCount() {
    std::cout << employeeCount << '\n';
}
```

**Important restriction:** A `static` member function **cannot** directly access non-static members (`name`) because it has no `this` pointer / current object.

### 9. Modern C++ (C++17): `inline static` variables
Since C++17, `inline static` lets you initialize a static data member right inside the class definition without a separate out-of-line definition:

```cpp
class Employee {
public:
    inline static int employeeCount = 0;
};
```

### 10. Connection to Qt
- **`this` in Qt:** Passing `this` as the parent when creating child widgets (`new QPushButton("Click", this)`) registers the current widget as the button's parent for Qt ownership.
- **`::` / static APIs in Qt:** Class-level calls such as `QApplication::applicationName();` use `ClassName::` without operating on an individual instance.

### 11. Complete example — `Employee` with `this` and `inline static`
See [lesson18_this_and_static.cpp](examples/lesson18_this_and_static.cpp):

```cpp
#include <iostream>
#include <string>

class Employee {
private:
    std::string name;
    int age;

public:
    inline static int employeeCount = 0;

    Employee(const std::string& name, int age)
        : name(name), age(age) {
        employeeCount++;
    }

    Employee& setAge(int age) {
        this->age = age;
        return *this;
    }

    void display() const {
        std::cout << "Name: " << name << '\n';
        std::cout << "Age: " << age << '\n';
    }

    static void displayCount() {
        std::cout << "Total employees: " << employeeCount << '\n';
    }
};

int main() {
    Employee e1("Ganesh", 25);
    Employee e2("Rahul", 28);

    e1.setAge(26);
    e1.display();
    e2.display();

    Employee::displayCount();
    return 0;
}
```

### 12. Practice exercises
Starter file: [lesson18_this_static_practice.cpp](exercises/lesson18_this_static_practice.cpp)

1. Create a `BankAccount` class with a private `balance` member and use `this->balance` in its constructor.
2. Add a method that updates `balance` and returns `*this` to enable method chaining.
3. Add a static `accountCount` member and increment it in the constructor.
4. Add `static void displayAccountCount()` and call `BankAccount::displayAccountCount()` directly.

### 13. Lesson recap

| Concept | Remember |
|---|---|
| `this` | Pointer to the current object |
| `this->member` | Access current object's member |
| `*this` / `return *this` | Current object itself / enables method chaining |
| `static` data member | Single shared variable for the whole class |
| `inline static` | C++17 in-class static initialization |
| `static` member function | Callable via `ClassName::func()` without an object (no `this`) |

**Next up:** Lesson 19: `const` Correctness in C++ — read-only objects, `const` references, `const` member functions, and how `const` appears throughout Qt APIs.

---

## Lesson 19: `const` Correctness in C++

### 1. The problem: Not every function should modify data
Passing a non-const reference (`void displayEmployee(Employee& employee)`) allows a display helper to accidentally mutate `employee.salary = 0;`. We need to grant read-only access while letting the compiler forbid modifications.

### 2. `const` variables
`const` objects must be initialized when declared (`const int age; // Error`) and cannot be reassigned afterward (`age = 30; // Error`).

### 3. `const` with pointers
Reading rule: **`const` before `*` protects the data; `const` after `*` protects the pointer.**

| Declaration | Change data through pointer? | Change pointer address? |
|---|---|---|
| `int* ptr` | Yes | Yes |
| `const int* ptr` | No | Yes |
| `int* const ptr` | Yes | No |
| `const int* const ptr` | No | No |

### 4. `const` references (`const T&`)
Passing large objects by value copies them; passing by `const Employee&` gives **read-only access without copying**.

```cpp
void displayName(const std::string& name) {
    std::cout << name << '\n';
    // name = "Rahul"; // Error: cannot modify through const reference
}
```

### 5. `const` member functions
Place `const` after the parameter list of read-only member functions to promise they will not modify ordinary non-`mutable` members:

```cpp
void display() const {
    std::cout << name << " " << salary << '\n';
    // salary = 0; // Error inside const member function
}
```

**Important consequence:** On a `const Employee` object, the compiler only allows calling **`const` member functions** (`display()`, `getSalary()`), never non-`const` mutators.

### 6. Const correctness in a complete class
See [lesson19_const_correctness.cpp](examples/lesson19_const_correctness.cpp):

```cpp
#include <iostream>
#include <string>

class Employee {
private:
    std::string name;
    double salary;

public:
    Employee(const std::string& name, double salary)
        : name(name), salary(salary) {}

    void display() const {
        std::cout << name << " " << salary << '\n';
    }

    double getSalary() const {
        return salary;
    }

    void setSalary(double newSalary) {
        salary = newSalary;
    }
};
```

| Function | Modifies object? | Marked `const`? |
|---|---|---|
| `display()` | No | Yes |
| `getSalary()` | No | Yes |
| `setSalary()` | Yes | No |

### 7. `mutable` — controlled internal exceptions
A `mutable` member (such as an internal display counter or cache) may still be modified inside a `const` member function when logical object state does not change:

```cpp
class Employee {
private:
    std::string name;
    mutable int displayCount = 0;

public:
    explicit Employee(const std::string& name) : name(name) {}

    void display() const {
        displayCount++; // Allowed because `displayCount` is `mutable`
        std::cout << name << '\n';
    }
};
```

Use `mutable` sparingly for internal bookkeeping/caching, not to bypass `const` correctness.

### 8. Connection to Qt
Qt signatures use `const` everywhere:
- `QString getName() const;` — promises not to mutate the object's logical state.
- `void processData(const QString& data);` — avoids copying while guaranteeing read-only access.
- `const QWidget* widget;` — pointer through which the widget cannot be modified.

### 9. Practice exercises
Starter file: [lesson19_const_practice.cpp](exercises/lesson19_const_practice.cpp)

1. Create a `Product` class with `name` and `price`, `display() const`, `getPrice() const`, and non-const `setPrice(...)`.
2. Instantiate a `const Product` object and test which member calls compile.
3. Write a function accepting `const Product&` and observe what happens if you try to modify its price.
4. Write examples of all four pointer forms (`int*`, `const int*`, `int* const`, `const int* const`) and test which operations compile.

### 10. Lesson recap

| Concept | Main purpose |
|---|---|
| `const int age = 25;` | Prevent changing a variable |
| `const int* ptr` | Prevent modifying data through a pointer |
| `int* const ptr` | Prevent changing the pointer address |
| `const T&` | Read-only access without copying |
| `function() const` | Promise not to modify ordinary object state |
| `mutable` | Permit specific internal modifications inside `const` functions |

**Central idea:** `const` communicates intent, prevents accidental mutations, and lets the compiler catch bugs at compile time.

**Next up:** Lesson 20: C++ Type Casting (continued in [A5 — Casting, Exceptions & Templates](../A5_Casting_Exceptions_Templates/reading.md)).

---

## Lesson 22: Inheritance in C++

*(Continuing OOP & class hierarchies after [Lesson 21](../A5_Casting_Exceptions_Templates/reading.md))*

### 1. The problem: Repeated code across related classes
UI components (`QPushButton`, checkboxes, text boxes, labels) share common capabilities (geometry, visibility, enable/disable, painting, events). Copying those members into every class creates duplication and maintenance bugs.

### 2. What is inheritance?
**Inheritance** lets a **derived (child) class** reuse accessible members from a **base (parent) class** and add specialized behavior:

```cpp
#include <iostream>

class Animal {
public:
    void eat() { std::cout << "Animal is eating\n"; }
};

class Dog : public Animal {
public:
    void bark() { std::cout << "Dog is barking\n"; }
};
```

A `Dog` object can call both `dog.eat()` (inherited) and `dog.bark()` (its own).

### 3. The "is-a" rule vs. composition ("has-a")
Only use inheritance for genuine **is-a** relationships (`Dog` is an `Animal`, `Employee` is a `Person`, `QPushButton` is a `QWidget`). For **has-a** relationships (`Car` has an `Engine`), use **composition** instead.

### 4. Access specifiers & inheritance modes

| Access specifier | Accessible inside derived class? | Accessible from outside? |
|---|---|---|
| `public` | Yes | Yes |
| `protected` | Yes | No |
| `private` | No (not directly) | No |

| Inheritance mode | Base `public` becomes | Base `protected` becomes |
|---|---|---|
| `public` | `public` | `protected` |
| `protected` | `protected` | `protected` |
| `private` | `private` | `private` |

Base `private` members still exist in the derived object, but cannot be accessed directly by derived classes under any mode. Use `public` inheritance for standard **is-a** hierarchies.

### 5. Constructors & destructors in inheritance
Forward arguments to the base constructor using the member initializer list (`: Animal(name)`):

```cpp
class Animal {
public:
    explicit Animal(const std::string& name) {
        std::cout << "Animal constructor: " << name << '\n';
    }
    virtual ~Animal() { std::cout << "Animal destructor\n"; }
};

class Dog : public Animal {
public:
    explicit Dog(const std::string& name) : Animal(name) {
        std::cout << "Dog constructor\n";
    }
    ~Dog() override { std::cout << "Dog destructor\n"; }
};
```

- **Construction order:** Base first → Derived second.
- **Destruction order:** Derived first → Base second (reverse order).

### 6. Function overriding (`virtual` and `override`)
- **`virtual`** enables runtime dispatch when called through a base pointer or reference.
- **`override`** asks the compiler to verify that the derived signature actually overrides a base `virtual` function.

```cpp
class Animal {
public:
    virtual void makeSound() const { std::cout << "Some animal sound\n"; }
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void makeSound() const override { std::cout << "Woof!\n"; }
};
```

### 7. Base pointers & virtual destructors
See [lesson22_inheritance.cpp](examples/lesson22_inheritance.cpp):

```cpp
Dog dog;
Animal* animal = &dog;
animal->makeSound(); // Woof! (runtime dispatch because makeSound is virtual)
```

If `virtual` is omitted on `makeSound()`, calling through `Animal*` invokes `Animal::makeSound()`.

**Virtual destructor rule:** Always give polymorphic base classes a **`virtual` destructor** (`virtual ~Animal() = default;`). Otherwise, `delete animal;` when `animal` points to a `Dog` causes **undefined behavior** instead of running `~Dog()` then `~Animal()`.

### 8. How Qt uses inheritance
Qt's widget hierarchy is built on public inheritance:
`QObject` → `QWidget` → `QAbstractButton` → `QPushButton`

That is why `QPushButton` inherits `setEnabled()`, `setVisible()`, etc., and why custom widgets subclass `QWidget` (`class MyWidget : public QWidget`).

### 9. Practice exercises
Starter file: [lesson22_inheritance_practice.cpp](exercises/lesson22_inheritance_practice.cpp)

1. **Basic inheritance:** Build `Animal` (`eat()`) and `Dog : public Animal` (`bark()`), and call both.
2. **Constructor/destructor order:** Add constructors and destructors with print messages to observe lifecycle order.
3. **Function overriding:** Add `virtual void makeSound() const` to `Animal` and `override` it in `Dog`.
4. **Base pointer:** Point `Animal*` at a `Dog` and call `makeSound()` through it.

### 10. Lesson recap

| Concept | Meaning |
|---|---|
| Inheritance | Deriving a class from another class |
| Base / Derived class | Parent class / child class |
| Public inheritance | Preserves the public **is-a** relationship |
| `protected` | Accessible inside derived classes, hidden outside |
| Constructor / Destructor order | Base → Derived on construct; Derived → Base on destroy |
| `virtual` / `override` | Runtime dispatch / compiler-checked overriding |
| Virtual destructor | Safe cleanup when deleting derived objects via a base pointer |

**Next up:** Lesson 23: Runtime Polymorphism in C++ — how `virtual` dispatch works conceptually and how Qt uses polymorphism extensively.

---

## Lesson 23: Runtime Polymorphism in C++

### 1. The problem: One interface, different behaviors
When multiple types (`Developer`, `Manager`, `Designer`) share a conceptual operation (`work()`), calling each type separately doesn't scale cleanly. We want one common interface that processes any derived object without knowing its concrete type at compile time.

### 2. What is polymorphism?
*Poly* (many) + *morph* (forms): **one interface, many forms of behavior.** The caller invokes `work()`, and each object executes its own implementation.

### 3. Why inheritance alone is not enough
Without `virtual`, calling `animal->makeSound()` through an `Animal*` pointer binds statically to `Animal::makeSound()` based on the pointer's declared type—even when pointing to a `Dog`.

### 4. The solution: Virtual functions (`virtual` + `override`)
```cpp
class Animal {
public:
    virtual void makeSound() const {
        std::cout << "Some animal sound\n";
    }
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void makeSound() const override {
        std::cout << "Woof!\n";
    }
};

class Cat : public Animal {
public:
    void makeSound() const override {
        std::cout << "Meow!\n";
    }
};
```

Calling `animal->makeSound()` through `Animal*` now dispatches to `Dog::makeSound()` or `Cat::makeSound()` based on the actual object at runtime.

### 5. Conceptual runtime dispatch (`vtable` / `vptr`)
Conceptually, compilers implement dynamic dispatch by tracking an object's runtime type (commonly via a virtual table `vtable` and virtual pointer `vptr`, though the standard does not mandate a specific mechanism). You don't write vtables manually—the compiler and runtime handle dispatch automatically.

### 6. Why base-class pointers/references are so useful
A single helper like `void makeAnimalSound(const Animal& animal) { animal.makeSound(); }` works for `Dog`, `Cat`, and any future `Animal` subclass without modifying `makeAnimalSound`.

### 7. Abstract classes and pure virtual functions (`= 0`)
When a base class shouldn't be instantiated directly and every derived class *must* supply its own implementation, declare a **pure virtual function**:

```cpp
class Animal {
public:
    virtual void makeSound() const = 0; // pure virtual
    virtual ~Animal() = default;
};
```

- Any class with at least one pure virtual function is an **abstract class** (`Animal a; // Error`).
- A derived class becomes **concrete** once it implements all inherited pure virtual functions; otherwise it remains abstract too.

### 8. Where Qt uses runtime polymorphism
Every Qt widget (`QPushButton`, `QLabel`, `QLineEdit`) inherits from `QWidget`. Qt uses `virtual` functions heavily for events and painting:

```cpp
class MyWidget : public QWidget {
protected:
    void paintEvent(QPaintEvent* event) override {
        QPainter painter(this);
        painter.drawText(50, 50, "Hello Qt!");
    }
};
```

Qt's event system holds `QWidget*` / invokes virtual `paintEvent()`, and your overridden `MyWidget::paintEvent()` executes automatically when Qt repaints the widget.

### 9. Complete example — `Employee` polymorphism
See [lesson23_polymorphism.cpp](examples/lesson23_polymorphism.cpp):

```cpp
#include <iostream>

class Employee {
public:
    virtual void work() const = 0;
    virtual ~Employee() = default;
};

class Developer : public Employee {
public:
    void work() const override {
        std::cout << "Developer writes code\n";
    }
};

class Manager : public Employee {
public:
    void work() const override {
        std::cout << "Manager manages projects\n";
    }
};

void assignWork(const Employee& employee) {
    employee.work();
}

int main() {
    Developer developer;
    Manager manager;

    assignWork(developer); // Developer writes code
    assignWork(manager);   // Manager manages projects
    return 0;
}
```

Polymorphism works through both **base-class pointers** and **base-class references**, and a `virtual` destructor keeps polymorphic deletion safe.

### 10. Lesson recap

| Concept | Purpose |
|---|---|
| Polymorphism | Same interface, different behaviors |
| `virtual` | Enables runtime dispatch |
| `override` | Compiler checks intended overriding |
| Base pointer / reference | Common interface to derived objects |
| Pure virtual function (`= 0`) | Requires derived classes to implement behavior |
| Abstract class | Cannot be instantiated directly |
| Virtual destructor | Safe cleanup when deleting via base pointer |

**Next up:** Lesson 24: Composition vs. Inheritance — deciding when one class should inherit from another ("is-a") versus contain it as a member ("has-a").

---

## Lesson 24: Composition vs. Inheritance in C++

### 1. The problem: Not every relationship is "is-a"
Inheriting `class Car : public Engine` models *"a Car is an Engine"*, which is false—a car **has** an engine, wheels, and brakes. Reusing code by misusing inheritance creates fragile, misleading hierarchies.

### 2. What is composition?
**Composition** builds a class by holding objects of other classes as members (**has-a** relationship):

```cpp
class Engine {
public:
    void start() { std::cout << "Engine started\n"; }
};

class Car {
private:
    Engine engine;

public:
    void startCar() {
        engine.start();
        std::cout << "Car is ready\n";
    }
};
```

### 3. Mental distinction
- **Inheritance:** *What is this object?* (`Dog` is an `Animal`, `QPushButton` is a `QWidget`)
- **Composition:** *What does this object contain or use?* (`Person` has a `Heart`, `Car` has an `Engine`)

### 4. Object lifetime in composition
- **Construction:** Member objects are constructed **first** (in declaration order), then the containing class's constructor body runs.
- **Destruction:** The containing class's destructor body runs **first**, then member objects are destroyed in reverse declaration order automatically.

### 5. Inheritance vs. composition

| Feature | Inheritance ("is-a") | Composition ("has-a") |
|---|---|---|
| Relationship | Is-a | Has-a |
| Main purpose | Specialization & polymorphism | Combining functionality |
| Reuse | Inherits base interface/behavior | Delegates to member objects |
| Lifetime | Base subobject shares derived lifetime | Member lifetime tied to containing object |
| Flexibility | Tightly coupled to base class | Easy to swap components |

### 6. Composition + polymorphism: swappable strategies
See [lesson24_composition_strategy.cpp](examples/lesson24_composition_strategy.cpp):

```cpp
#include <iostream>
#include <memory>

class Notification {
public:
    virtual void send() const = 0;
    virtual ~Notification() = default;
};

class EmailNotification : public Notification {
public:
    void send() const override { std::cout << "Sending Email\n"; }
};

class SMSNotification : public Notification {
public:
    void send() const override { std::cout << "Sending SMS\n"; }
};

class User {
private:
    std::unique_ptr<Notification> notification;

public:
    void setNotification(std::unique_ptr<Notification> method) {
        notification = std::move(method);
    }

    void notify() const {
        if (notification) {
            notification->send();
        }
    }
};
```

Because `User` holds a `std::unique_ptr<Notification>`, the notification strategy can be switched at runtime (`EmailNotification` → `SMSNotification`), and replacing `notification` automatically destroys the previous one.

### 7. How this applies to Qt
```cpp
class MainWindow : public QMainWindow {
public:
    MainWindow(QWidget* parent = nullptr) : QMainWindow(parent) {
        auto* button = new QPushButton("Search", this);
        auto* searchBox = new QLineEdit(this);
    }
};
```
- **Inheritance:** `MainWindow : public QMainWindow` (*MainWindow is a specialized QMainWindow*).
- **Qt containment:** `button` and `searchBox` are owned via Qt's `QObject` parent-child hierarchy (distinct from direct C++ member-object composition, though both achieve containment and automatic cleanup).

### 8. Choosing between them

| Situation | Better starting point |
|---|---|
| `Dog` / `Animal`, `QPushButton` / `QWidget` | Inheritance |
| `Car` / `Engine` | Composition |
| `MainWindow` containing toolbar/search box | Composition / Qt parent-child containment |
| Swappable notification strategies | Composition + polymorphism |
| Reusing a few small utilities | Composition or helper functions |

**Guideline:** Prefer composition to combine functionality; use inheritance when you genuinely need a specialized subtype.

### 9. Practice exercises
Starter file: [lesson24_composition_practice.cpp](exercises/lesson24_composition_practice.cpp)

1. **Inheritance:** `Vehicle` (`start()`) and `Car : public Vehicle` (`playMusic()`).
2. **Composition:** `Battery` (`charge()`) inside `Mobile` (`useMobile()`).
3. **Design classification:** Decide inheritance vs. composition for Laptop/Computer, Laptop/Keyboard, Manager/Employee, House/Room, `QPushButton`/`QWidget`.
4. **Practical design:** Implement a runtime-switchable `User` notification system using composition + polymorphism.

### 10. Lesson recap
- Inheritance models **is-a**; composition models **has-a**.
- Member objects construct before the containing constructor body and destroy after the containing destructor body.
- Combining composition with polymorphism (`std::unique_ptr<Interface>`) enables runtime-swappable behavior.

**Next up:** Lesson 25: Operator Overloading in C++ — supporting `+`, `==`, and `<<` on custom classes and seeing how Qt uses operator overloading in `QString` and containers.

---

## Lesson 25: Operator Overloading in C++

### 1. The problem: Operators only know built-in types
Built-in operators (`+`, `==`) know how to add `int` or `double` values, but C++ doesn't automatically know what `d1 + d2` should mean for a custom `Distance` class unless you define it.

### 2. What is operator overloading?
**Operator overloading** defines how an existing C++ operator behaves on a user-defined type:

```cpp
class Distance {
public:
    int meters;

    Distance operator+(const Distance& other) const {
        return Distance{meters + other.meters};
    }
};
```

| Part | Meaning |
|---|---|
| `Distance` | Return type |
| `operator+` | Overloaded addition operator |
| `const Distance& other` | Right-hand operand |
| Trailing `const` | Promises not to modify the left-hand object (`*this`) |

### 3. How `d1 + d2` is interpreted
A member binary operator `d1 + d2` is interpreted as `d1.operator+(d2)`—`d1` is the current object (`this`) and `d2` is passed as `other`.

### 4. Why `const Distance&` and trailing `const`?
- `const Distance& other` avoids copying the right-hand object and prevents accidental mutation of it.
- The trailing `const` ensures `d1 + d2` does not mutate `d1` and allows adding `const` objects.

### 5. Overloading `==`
```cpp
bool operator==(const Distance& other) const {
    return meters == other.meters;
}
```
Returns `bool` because equality answers a true/false question.

### 6. Overloading `<<` (stream output)
See [lesson25_operator_overloading.cpp](examples/lesson25_operator_overloading.cpp):

```cpp
#include <iostream>

class Distance {
public:
    int meters;

    friend std::ostream& operator<<(std::ostream& out, const Distance& distance) {
        out << distance.meters << " meters";
        return out;
    }
};
```

- `<<` is overloaded as a **non-member** function because the left operand is `std::ostream&` (`std::cout`), not `Distance`.
- Returning `std::ostream&` enables chaining (`std::cout << d << '\n';`).
- `friend` grants a non-member function access to `private` and `protected` members when needed.

### 7. Rules & restrictions
1. You cannot invent new operator symbols.
2. You cannot change precedence, associativity, or operand count (arity).
3. At least one operand must be a user-defined type (`int operator+(int, int)` is invalid).
4. Operators such as `::`, `.`, `.*`, and `?:` cannot be overloaded.
5. `=`, `[]`, `()`, and `->` must be overloaded as member functions.

### 8. How Qt uses operator overloading
Qt uses operator overloading extensively so types feel natural:
- `QString fullName = firstName + " " + lastName;`
- `if (firstName == "Bhagiradh")`
- `qDebug() << fullName;`

### 9. Common operators

| Operator | Common purpose |
|---|---|
| `+`, `-` | Combine or subtract |
| `==`, `!=` | Equality / inequality |
| `<`, `>` | Ordering |
| `<<` | Stream output |
| `[]` | Indexing |
| `()` | Function-call behavior |
| `=` | Assignment |

Only overload operators when their meaning is intuitive to readers.

### 10. Practice exercises
Starter file: [lesson25_operator_overloading_practice.cpp](exercises/lesson25_operator_overloading_practice.cpp)

1. **Addition:** Create a `Money` class with `rupees` and overload `+`.
2. **Equality:** Overload `==` on `Money`.
3. **Output:** Overload `<<` so `std::cout << Money{500};` prints `500 rupees`.
4. **Qt connection:** Inspect how `QString` supports `"Hello " + QString("World")`.

### 11. Lesson recap
- Operator overloading customizes existing operators for user-defined types.
- Member (`operator+`, `operator==`) and non-member (`operator<<`) overloads serve different operand positions.
- Use `const T&` parameters and trailing `const` on non-mutating operators.

**Next up:** Lesson 26: Templates in C++ (continued in [A5 — Casting, Exceptions & Templates](../A5_Casting_Exceptions_Templates/reading.md)).

---

## Connect it
Ask yourself:
1. Which C++ or Qt concept does this build on?
2. What real application would need this?
3. When would this approach be unnecessary or risky?
4. Which similar concept could be confused with it?

## Test it
Answer the checkpoint questions without looking at the reading. Do not reveal solutions to yourself until you have attempted all questions.
