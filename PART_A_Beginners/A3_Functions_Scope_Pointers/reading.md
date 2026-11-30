# A3 Functions Scope Pointers

## Lesson 7: Functions — Breaking Large Programs into Reusable Pieces

*(Continuing from [A2 — C++ Foundations](../A2_Cpp_Foundations/reading.md))*

### 1. The problem: What happens when a program becomes large?
Putting everything (customer registration, deposits, withdrawals, interest, reports) inside a single 2,000-line `main()` causes several problems:
1. Finding a specific operation becomes difficult.
2. Identical logic gets duplicated in multiple places.
3. Fixing one operation becomes risky.
4. Understanding the overall program becomes harder.

**Root cause:** We haven't divided our program into manageable responsibilities. **Functions** solve this.

### 2. What is a function?
A function is a named, reusable block of code that performs a particular task—like pressing Start on a washing machine (`startWashing()`) without manually triggering every internal step. You define the task once, call it whenever needed, and control returns to the caller when it finishes.

### 3. Your first function
```cpp
#include <iostream>

// Function definition
void greet() {
    std::cout << "Welcome to C++!\n";
}

int main() {
    greet(); // Function call
    return 0;
}
```

| Part | Meaning |
|---|---|
| `void` | Function doesn't return a value |
| `greet` | Function name |
| `()` | Parameter list |
| `{ }` | Function body |

When `main()` hits `greet()`, execution jumps into `greet()`, runs its body, and returns to the next statement in `main()`.

### 4. Why do we need parameters?
Without parameters, we'd have to duplicate functions like `greetGanesh()` and `greetRahul()`. A **parameter** lets a function receive input from the caller:

```cpp
#include <iostream>
#include <string>

void greet(std::string name) {
    std::cout << "Hello " << name << "!\n";
}

int main() {
    greet("Ganesh");
    greet("Rahul");
    greet("Arun");
    return 0;
}
```

- **Parameter:** Variable declared in the function definition (`name` in `void greet(std::string name)`).
- **Argument:** Actual value supplied during the function call (`"Ganesh"` in `greet("Ganesh")`).

### 5. Multiple parameters
Arguments match parameters **by position** (order matters):

```cpp
#include <iostream>

void calculateTotal(double price, int quantity) {
    double total = price * quantity;
    std::cout << "Total: " << total << '\n';
}

int main() {
    calculateTotal(250.0, 4); // price = 250.0, quantity = 4 -> Total: 1000
    return 0;
}
```

### 6. Why do we need return values?
Sometimes we want a function to compute a result and hand it back to the caller using `return`:

```cpp
#include <iostream>

int add(int a, int b) {
    int result = a + b;
    return result;
}

int main() {
    int answer = add(10, 20);
    std::cout << "Answer: " << answer << '\n'; // 30
    return 0;
}
```

The type before the function name (`int` in `int add(...)`) declares what kind of value the function returns:

| Return type | What it returns |
|---|---|
| `int` | Integer |
| `double` | Decimal number |
| `char` | Character |
| `bool` | True or false |
| `std::string` | Text |
| `void` | Nothing |

### 7. Important: `return` vs. `std::cout`
- `std::cout` **displays** information on the console, so the caller cannot capture or reuse the result in further calculations.
- `return` **gives a value back** to the caller so it can be stored, compared, combined in expressions, or printed later.

### 8. Function declaration vs. definition
C++ needs to know a function's signature before it is called. If `main()` appears before the implementation, write a **function declaration** (prototype) above `main()`:

```cpp
#include <iostream>

// Function declaration (prototype)
int add(int a, int b);

int main() {
    int answer = add(10, 20);
    std::cout << answer << '\n';
    return 0;
}

// Function definition (implementation)
int add(int a, int b) {
    return a + b;
}
```

| Term | Purpose |
|---|---|
| Declaration | Tells the compiler the function exists and describes its interface |
| Definition | Contains the actual implementation |
| Function call | Requests the function to execute |

### 9. Variable scope — where can a variable be accessed?
A **local variable** is accessible only within the block where it is declared (subject to nested scope rules):

```cpp
#include <iostream>

void display() {
    int number = 100;
    std::cout << number << '\n';
}

int main() {
    display();
    // std::cout << number; // Error: number is local to display()
    return 0;
}
```

Different functions can declare local variables with the same name—they are separate variables in independent scopes, so modifying one does not affect the other.

### 10. Practical example: Banking application
See [lesson7_banking_functions.cpp](examples/lesson7_banking_functions.cpp):

```cpp
#include <iostream>

double calculateBalance(double balance, double deposit) {
    return balance + deposit;
}

int main() {
    double currentBalance = 5000.0;
    double depositAmount = 1500.0;

    currentBalance = calculateBalance(currentBalance, depositAmount);

    std::cout << "Updated balance: " << currentBalance << '\n'; // 6500
    return 0;
}
```

Notice the separation of responsibilities: `main()` manages program flow while `calculateBalance()` performs the calculation.

### 11. How functions connect to Qt
In Qt GUI applications, actions (such as clicking a Deposit button) invoke member functions (slots or callables) connected to signals:

```cpp
connect(ui->depositButton,
        &QPushButton::clicked,
        this,
        &MainWindow::depositMoney);
```

### 12. Practice exercises
Starter file: [lesson7_functions_practice.cpp](exercises/lesson7_functions_practice.cpp)

1. **Greeting:** Write `greet` accepting a name and printing a greeting.
2. **Calculator:** Write `int multiply(int a, int b);`, call it from `main()`, and print the result.
3. **Eligibility:** Write `bool isEligible(int age);` (`true` for `18` or above, `false` otherwise) and use it in an `if` statement.
4. **Mini calculator:** Write separate functions for addition, subtraction, multiplication, and division (handling division by zero), and call them from `main()`.

### 13. Lesson recap

| Concept | Meaning |
|---|---|
| Function | Reusable block of code |
| Parameter | Input variable in function definition |
| Argument | Actual value passed during a call |
| `return` | Sends a result back to the caller |
| `void` | Function returns no value |
| Declaration | Announces the function interface |
| Definition | Implements the function |
| Scope | Determines where a variable can be accessed |

**Next up:** Lesson 8: Function Overloading, Default Arguments, and Inline Functions.

---

## Lesson 8: Function Overloading, Default Arguments & Inline Functions

### 1. Function overloading
**Problem:** Performing the same logical operation (such as addition) on different input types or parameter counts without inventing separate names like `addInts` and `addDoubles`.

**Solution:** Define multiple functions with the **same name** and **different parameter lists** (different types or different counts). The compiler picks the best match via **overload resolution**.

```cpp
#include <iostream>

int add(int a, int b) {
    return a + b;
}

double add(double a, double b) {
    return a + b;
}

int add(int a, int b, int c) {
    return a + b + c;
}

int main() {
    std::cout << add(10, 20) << '\n';       // 30  -> int add(int, int)
    std::cout << add(10.5, 20.5) << '\n';   // 31  -> double add(double, double)
    std::cout << add(10, 20, 30) << '\n';   // 60  -> int add(int, int, int)
    return 0;
}
```

**Important rule:** Return type alone cannot distinguish overloaded functions:

```cpp
// Invalid: identical name and parameter list
int calculate(int a, int b);
double calculate(int a, int b);
```

### 2. Default arguments
**Problem:** Repeatedly passing the same common argument value on most calls.

**Solution:** Provide default values for trailing parameters:

```cpp
#include <iostream>

double calculatePrice(double price, double discount = 10) {
    return price - (price * discount / 100);
}

int main() {
    std::cout << calculatePrice(1000) << '\n';     // 900 (uses default discount = 10)
    std::cout << calculatePrice(1000, 20) << '\n'; // 800 (overrides default with 20)
    return 0;
}
```

**Rules:**
- Default arguments must come **after** required arguments (for example, `void display(int age, int marks = 0);`, not `void display(int age = 18, int marks);`), so positional arguments stay unambiguous.
- If a function has a separate declaration and definition, specify the default argument in the **declaration only** (do not repeat it in the definition).

### 3. Inline functions
**Problem:** Very small functions called frequently can incur function-call overhead.

**Solution:** Marking a function `inline` suggests to the compiler that it may substitute the function body directly at the call site:

```cpp
inline int square(int number) {
    return number * number;
}
```

**Key points:**
- `inline` is a **suggestion**, not a command—modern compilers decide independently whether to inline a function (and may inline functions without the keyword).
- `inline` is especially useful in **header files**, because an inline function can be defined in multiple translation units under the One Definition Rule (ODR) as long as the definitions match the required rules.

### 4. Comparison

| Concept | Problem it solves |
|---|---|
| Function overloading | Same operation, different parameter lists |
| Default arguments | Avoid repeatedly passing common values |
| Inline functions | Lets the compiler consider substituting small bodies & allows header definitions |

### 5. Practical example combining all three
See [lesson8_overloading_defaults_inline.cpp](examples/lesson8_overloading_defaults_inline.cpp):

```cpp
#include <iostream>

// Function overloading
int multiply(int a, int b) {
    return a * b;
}

double multiply(double a, double b) {
    return a * b;
}

// Default argument
double calculateBill(double price, int quantity = 1) {
    return price * quantity;
}

// Inline function
inline bool isAvailable(int stock) {
    return stock > 0;
}

int main() {
    std::cout << "Integer multiplication: " << multiply(5, 4) << '\n';
    std::cout << "Decimal multiplication: " << multiply(2.5, 4.0) << '\n';
    std::cout << "Bill: " << calculateBill(500) << '\n';
    std::cout << "Bill: " << calculateBill(500, 3) << '\n';

    if (isAvailable(10)) {
        std::cout << "Product available\n";
    }

    return 0;
}
```

Output:
```text
Integer multiplication: 20
Decimal multiplication: 10
Bill: 500
Bill: 1500
Product available
```

### 6. Connection to Qt
Qt APIs rely heavily on overloading and default arguments—for example:
```cpp
QString a = QString::number(100);
QString b = QString::number(10.5, 'f', 2);
```
Both call `QString::number`, resolved by parameter types/counts.

### 7. Practice exercises
Starter file: [lesson8_functions_advanced_practice.cpp](exercises/lesson8_functions_advanced_practice.cpp)

1. **Overloading (`area`):** Define two `area` functions—one taking a square's side, one taking a rectangle's length and width.
2. **Default arguments (`calculateInterest`):** Calculate simple interest $I = \frac{P \times R \times T}{100}$ with `rate` (e.g. `5`) and `time` having default values.
3. **Inline (`isEven`):** Define `inline bool isEven(int number)` and test it inside an `if` statement.

### 8. Lesson recap
- Function overloading requires different parameter lists (types and/or counts)—never return type alone.
- Default arguments must trail required parameters and belong in the declaration when split.
- `inline` permits header definitions across translation units and hints at call-site substitution.

**Next up:** Lesson 9: Recursion — when a function calls itself, and how to reason about it without infinite calls.

---

## Lesson 9: Recursion — A Function Calling Itself

### 1. The problem: Self-similar subproblems
Counting a stack of 5 boxes can be framed recursively: remove the top box, count the remaining 4 boxes, and add 1:
$$Count(5) = 1 + Count(4), \quad Count(4) = 1 + Count(3), \dots$$
Keep reducing the problem until you reach a case you already know how to solve.

### 2. What is recursion?
**Recursion** is a technique where a function calls itself to solve a smaller version of the same problem:

```cpp
#include <iostream>

void countDown(int number) {
    if (number == 0) {
        return;
    }
    std::cout << number << '\n';
    countDown(number - 1);
}

int main() {
    countDown(5);
    return 0;
}
```

Output:
```text
5
4
3
2
1
```

### 3. Two essential parts of recursion
1. **Base case** — when should recursion stop?
   ```cpp
   if (number == 0) {
       return;
   }
   ```
   Without a base case, the function keeps calling itself until the call stack runs out of space.
2. **Recursive case** — how does the problem get smaller?
   ```cpp
   countDown(number - 1);
   ```
   Trace: `countDown(5)` → `countDown(4)` → `countDown(3)` → `countDown(2)` → `countDown(1)` → `countDown(0)` (base case).

**Rule:** Every recursive call must make progress toward the base case.

### 4. What happens in memory? Call stack & stack unwinding
Each function call creates a new **call-stack frame** holding that call's parameters and local variables:

```cpp
void show(int number) {
    if (number == 0) {
        return;
    }
    show(number - 1);
    std::cout << number << '\n';
}
```

For `show(3);`:
- **Going deeper (building frames):** `show(3)` → `show(2)` → `show(1)` → `show(0)` (hits base case and returns).
- **Stack unwinding (returning in reverse order):**
  - `show(0)` returns.
  - `show(1)` resumes and prints `1`.
  - `show(2)` resumes and prints `2`.
  - `show(3)` resumes and prints `3`.

Output:
```text
1
2
3
```

### 5. Classic example: Factorial
Mathematically, $n! = n \times (n - 1)!$ with base case $0! = 1$. See [lesson9_recursion_factorial.cpp](examples/lesson9_recursion_factorial.cpp):

```cpp
#include <iostream>

int factorial(int number) {
    if (number == 0) {
        return 1;
    }
    return number * factorial(number - 1);
}

int main() {
    int result = factorial(5);
    std::cout << "Factorial: " << result << '\n'; // 120
    return 0;
}
```

Expansion:
$$5 \times \text{factorial}(4) = 5 \times 4 \times 3 \times 2 \times 1 \times \text{factorial}(0) = 120$$

### 6. Recursion vs. iteration

| Recursion | Iteration (loops) |
|---|---|
| Function calls itself | Uses `for` / `while` / `do-while` |
| Allocates call-stack frames | Usually uses a single function frame |
| Expresses self-similar problems cleanly | Straightforward for simple repetition |
| Can consume significant stack space | Avoids recursive stack growth |

Use loops for simple tasks (like counting 1 to 100); use recursion when the problem naturally divides into smaller versions of itself (trees, directory traversal, divide-and-conquer).

### 7. Danger: Stack overflow
```cpp
void repeat() {
    repeat(); // No base case -> exhausts call stack -> stack overflow
}
```
Even with a base case, extremely deep recursion can still exhaust available call-stack space.

### 8. Connection to DSA
Traversing nested folders (open folder → process files → recurse on subfolders) is the same recursive pattern used in binary trees, binary search, merge sort, quick sort, and backtracking.

### 9. Practice exercises
Starter file: [lesson9_recursion_practice.cpp](exercises/lesson9_recursion_practice.cpp)

1. **Countdown:** Recursively print numbers from `10` down to `1`.
2. **Sum of numbers:** Implement `int sum(int number)` computing $1 + 2 + \dots + n$ (e.g. `sum(5) == 15`).
3. **Factorial:** Re-implement `factorial` from memory without looking at the reading.
4. **Predict the output:** Trace `display(3)` on paper before running it, paying attention to the `std::cout` lines *before* and *after* the recursive call.

### 10. Lesson recap

| Concept | Meaning |
|---|---|
| Recursion | Function calling itself |
| Base case | Condition that stops recursion |
| Recursive case | Function solves a smaller version of the problem |
| Call stack | Stores frames for active function calls |
| Stack unwinding | Returning through active recursive calls |
| Stack overflow | Running out of available call-stack space |

**Next up:** Lesson 10: Arrays — how to store and work with multiple values using a single variable name.

---

## Lesson 10: Arrays — Storing Multiple Values Together

### 1. The problem: Managing multiple values
Declaring separate variables (`student1`, `student2`, ..., `student100`) does not scale and prevents processing related values uniformly in loops.

**Root cause:** Related data of the same category is stored in separate variables instead of a single collection. **Arrays** solve this.

### 2. What is an array?
An **array** is a collection of elements of the same data type stored in **contiguous memory locations**:

```cpp
int marks[5] = {85, 90, 78, 95, 88};
```

- `int` — element type
- `marks` — array name
- `[5]` — fixed capacity of 5 elements
- `{85, 90, 78, 95, 88}` — initial values at indexes `0` through `4`

### 3. Why does array indexing start at zero?

| Index | Value |
|---|---|
| `0` | `85` |
| `1` | `90` |
| `2` | `78` |
| `3` | `95` |
| `4` | `88` |

An index represents the **offset** from the start of the array:
$$\text{Address} = \text{BaseAddress} + (\text{Index} \times \text{sizeof}(T))$$

For 4-byte integers:
- Index `0` → base address (`+ 0`)
- Index `1` → base address `+ 4`
- Index `2` → base address `+ 8`

### 4. Accessing and modifying array elements
```cpp
#include <iostream>

int main() {
    int marks[5] = {85, 90, 78, 95, 88};

    std::cout << marks[0] << '\n'; // 85
    std::cout << marks[3] << '\n'; // 95

    marks[2] = 100; // Array is now: 85, 90, 100, 95, 88
    return 0;
}
```

### 5. Common trap: Out-of-bounds access
For an array of size `N`, valid indexes are `0` to `N - 1`. Accessing `marks[5]` on a 5-element array is **out-of-bounds access**, which causes **undefined behavior** (garbage output, crashes, or silent corruption).

### 6. Combining arrays with loops
Arrays store multiple values; loops process them systematically (`marks[0]` through `marks[4]`):

```cpp
#include <iostream>

int main() {
    int marks[5] = {85, 90, 78, 95, 88};

    for (int i = 0; i < 5; i++) {
        std::cout << marks[i] << '\n';
    }

    return 0;
}
```

### 7. Calculating the average of an array
$$\text{Average} = \frac{\text{Sum of marks}}{\text{Number of students}}$$

See [lesson10_arrays_and_std_array.cpp](examples/lesson10_arrays_and_std_array.cpp):

```cpp
#include <iostream>

int main() {
    int marks[5] = {85, 90, 78, 95, 88};
    int sum = 0;

    for (int i = 0; i < 5; i++) {
        sum = sum + marks[i];
    }

    double average = static_cast<double>(sum) / 5;

    std::cout << "Total: " << sum << '\n';       // 436
    std::cout << "Average: " << average << '\n'; // 87.2
    return 0;
}
```

`static_cast<double>(sum)` prevents integer division from truncating `.2`.

### 8. Taking array input from the user
```cpp
#include <iostream>

int main() {
    int marks[5];

    for (int i = 0; i < 5; i++) {
        std::cout << "Enter marks for student " << i + 1 << ": ";
        std::cin >> marks[i];
    }

    std::cout << "\nStudent marks:\n";
    for (int i = 0; i < 5; i++) {
        std::cout << marks[i] << '\n';
    }

    return 0;
}
```

`i + 1` is used only for human-friendly display (`1..5`), while array indexing remains `0..4`.

### 9. Modern C++ fixed-size arrays: `std::array`
`std::array` (`<array>`) wraps a fixed-size array with `.size()` and bounds-checked `.at()` (which throws an exception on invalid index):

```cpp
#include <array>
#include <iostream>

int main() {
    std::array<int, 5> marks = {85, 90, 78, 95, 88};

    for (int i = 0; i < marks.size(); i++) {
        std::cout << marks[i] << '\n';
    }

    std::cout << "Element at index 2: " << marks.at(2) << '\n';
    return 0;
}
```

### 10. C-style arrays vs. `std::array` vs. `std::vector`

| Feature | C-style array | `std::array` | `std::vector` |
|---|---|---|---|
| Size | Fixed | Fixed | Dynamic |
| Can resize? | No | No | Yes |
| `.size()` | No | Yes | Yes |
| Bounds-checked `.at()` | No | Yes | Yes |
| Standard C++ container | No | Yes | Yes |

When the number of elements isn't known ahead of time, `std::vector` lets the collection grow or shrink dynamically.

### 11. Connection to Qt
Qt provides container classes (`QList`, `QVector`, `QMap`, `QStringList`) built on the same principle—store related values together and iterate over them:

```cpp
QStringList devices = {"Keyboard", "Mouse", "Monitor"};

for (const QString &device : devices) {
    qDebug() << device;
}
```

### 12. Practice exercises
Starter file: [lesson10_arrays_practice.cpp](exercises/lesson10_arrays_practice.cpp)

1. **Basic array:** Create a 10-element integer array and print all elements with a `for` loop.
2. **Sum and average:** Read 5 numbers from the user and compute their sum and average.
3. **Largest element:** Find the largest element in `{12, 45, 7, 89, 23, 56}` without built-in max helpers (hint: assume the first element is largest, then compare the rest).
4. **Reverse display:** Print the array elements in reverse order without modifying the original array (hint: start at the last valid index and decrement).

### 13. Lesson recap

| Concept | Meaning |
|---|---|
| Array | Collection of same-type elements |
| Index | Zero-based position/offset of an element |
| Contiguous memory | Elements stored side by side in memory |
| Out-of-bounds | Accessing an index outside `0..N-1` (undefined behavior) |
| `std::array` | Fixed-size standard C++ container |
| `std::vector` | Dynamically resizable standard C++ container |

**Next up:** Lesson 11: Strings — how C++ represents and manipulates text, including the difference between C-style strings and `std::string`.

---

## Lesson 11: Strings — Working with Text in C++

### 1. The problem: `char` stores only one character
A `char` holds a single character (`char grade = 'A';`), not whole words or sentences like `"Ganesh"` or `"Software Development"`. Storing characters in an array (`char name[] = {'G', 'a', 'n', 'e', 's', 'h'};`) raises a critical question: *how does C++ know where the text ends?*

### 2. C-style strings and the null terminator
Traditional C-style strings end with a special **null terminator** `'\0'`:

```cpp
char name[] = {'G', 'a', 'n', 'e', 's', 'h', '\0'};
// Equivalent shorthand (compiler appends '\0' automatically):
char name2[] = "Ganesh";
```

C-style string functions scan characters until they hit `'\0'`. Without it, they read past the array into undefined behavior.

**Do not confuse:**
- `'\0'` — the null character (value 0)
- `'0'` — the character digit zero
- `"0"` — a string containing `'0'` followed by `'\0'`

### 3. The problem with managing character arrays
Fixed-size C-style arrays cannot be reassigned directly (`name = "Bhagiradh"; // Error`) and require manual capacity and copying management.

### 4. `std::string` — the modern C++ solution
Include `<string>` to use `std::string`, which manages storage, length, and resizing automatically:

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name = "Ganesh";
    std::cout << name << '\n';
    return 0;
}
```

| C-style string | `std::string` |
|---|---|
| Character array | C++ string class |
| Fixed array capacity | Can grow or shrink |
| Manual copying often required | Convenient assignment (`=`) |
| Must maintain `'\0'` termination | Manages its own representation |

Prefer `std::string` for everyday C++ code unless an API explicitly requires a C-style string.

### 5. Common operations with `std::string`
- **Assignment:**
  ```cpp
  std::string name = "Ganesh";
  name = "Bhagiradh";
  ```
- **Concatenation (`+`):**
  ```cpp
  std::string fullName = firstName + " " + lastName;
  ```
- **Append (`+=`):**
  ```cpp
  std::string message = "Hello";
  message += " Ganesh"; // "Hello Ganesh"
  ```
- **Length:** `name.length()` or `name.size()`
- **Character access:** `name[0]` (unchecked) or `name.at(0)` (bounds-checked, throws on invalid index)
- **Empty check & clear:** `name.empty()` and `name.clear()`
- **Substring:** `language.substr(0, 7)` extracts `7` characters starting at index `0` (`"Programming"` → `"Program"`)
- **Search:** `find()` returns the starting index or `std::string::npos` when not found:
  ```cpp
  std::string message = "Learning C++ is interesting";
  std::size_t position = message.find("C++");
  if (position != std::string::npos) {
      std::cout << "Found at index: " << position << '\n';
  }
  ```

### 6. Taking string input — `std::cin >>` vs. `std::getline()`
- `std::cin >> name` stops at whitespace (`"Ganesh Kumar"` → `"Ganesh"`).
- `std::getline(std::cin, name)` reads the entire line including spaces (`"Ganesh Kumar"`).

When mixing `std::cin >> age;` followed by `std::getline(std::cin, name);`, clear the leftover `'\n'` first:

```cpp
#include <iostream>
#include <limits>
#include <string>

int main() {
    int age;
    std::string name;

    std::cout << "Enter age: ";
    std::cin >> age;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter full name: ";
    std::getline(std::cin, name);

    std::cout << "Name: " << name << '\n';
    return 0;
}
```

### 7. Iterating through a string
Index-based or range-based `for` loop:

```cpp
std::string name = "Ganesh";

for (char ch : name) {
    std::cout << ch << '\n';
}
```

### 8. `char` vs. `std::string`

| Type | Stores | Literal syntax |
|---|---|---|
| `char` | One character | `'A'` (single quotes) |
| `std::string` | Text sequence | `"A"` (double quotes) |

### 9. Connection to Qt — `std::string` vs. `QString`
Qt uses `QString` across widgets, signals/slots, and internationalization (see [A6 — Basic Qt Classes](../../A6_Basic_Qt_Classes/reading.md) later):

```cpp
std::string cppText = "Hello";
QString qtText = QString::fromStdString(cppText);
std::string convertedBack = qtText.toStdString();
```

### 10. Complete example — Employee information
See [lesson11_employee_strings.cpp](examples/lesson11_employee_strings.cpp):

```cpp
#include <iostream>
#include <string>

int main() {
    std::string firstName;
    std::string lastName;
    std::string department;

    std::cout << "Enter first name: ";
    std::getline(std::cin, firstName);

    std::cout << "Enter last name: ";
    std::getline(std::cin, lastName);

    std::cout << "Enter department: ";
    std::getline(std::cin, department);

    std::string fullName = firstName + " " + lastName;

    std::cout << "\nEmployee Details\n";
    std::cout << "Name: " << fullName << '\n';
    std::cout << "Department: " << department << '\n';
    std::cout << "Name length: " << fullName.length() << '\n';

    return 0;
}
```

### 11. Practice exercises
Starter file: [lesson11_strings_practice.cpp](exercises/lesson11_strings_practice.cpp)

1. **Full name:** Read first name and last name with `std::getline()` and display the full name.
2. **Character counter:** Read a sentence and print its character count.
3. **Reverse display:** Read a string and print its characters in reverse order without using a built-in reverse function.
4. **Comparison:** Read two strings and check whether they are equal.
5. **Search:** Read a sentence and a word, then check whether the word exists using `.find()`.

### 12. Lesson recap

| Concept | Purpose |
|---|---|
| `char` | Stores one character |
| C-style string | Character array ending in `'\0'` |
| `std::string` | Convenient C++ text management |
| `+` / `+=` | Join or append strings |
| `.length()` | Gets string length |
| `.substr()` | Extracts part of a string |
| `.find()` | Searches for text (`std::string::npos` if missing) |
| `std::getline()` | Reads a complete line |
| `QString` | Qt's string class |

**Next up:** Lesson 12: Pointers — why store a variable's memory address instead of its value, and how this connects to Qt object and memory management.

---

## Lesson 12: Pointers — Understanding Memory Addresses

Pointers are foundational for Qt because Qt uses pointers extensively for objects, widgets, memory management, and communication between components.

### 1. The problem: Accessing a variable indirectly
Copying a variable (`int anotherSalary = salary;`) creates two independent storage locations—changing one does not change the other. We need indirect access to the original object when:
- Working with large objects without copying.
- Sharing and modifying data across functions.
- Managing dynamically created objects.
- Connecting components in Qt.

### 2. Memory addresses (`&`)
Every variable occupies a location in memory with a name, a value, and a memory address:

```cpp
#include <iostream>

int main() {
    int age = 25;

    std::cout << age << '\n';  // value: 25
    std::cout << &age << '\n'; // address (e.g., 0x61ff08)

    return 0;
}
```

- `age` gives the **value** stored in `age`.
- `&age` (the **address-of operator**) gives the **memory address** of `age`.

### 3. What is a pointer?
A **pointer** is a variable that stores the memory address of another object:

```cpp
int age = 25;
int* ptr = &age;
```

- `int* ptr` declares a pointer to an `int`.
- `&age` obtains the address of `age`.
- `ptr` holds that address (not `25` itself), while also having its own address in memory.

### 4. Dereferencing (`*ptr`)
The **dereference operator** `*` accesses the object at the address stored in the pointer:

```cpp
#include <iostream>

int main() {
    int age = 25;
    int* ptr = &age;

    std::cout << "Value: " << age << '\n';
    std::cout << "Address: " << &age << '\n';
    std::cout << "Pointer stores: " << ptr << '\n';
    std::cout << "Value through pointer: " << *ptr << '\n';

    return 0;
}
```

| Expression | Meaning |
|---|---|
| `age` | Value of `age` |
| `&age` | Address of `age` |
| `ptr` | Address stored inside `ptr` (`&age == ptr`) |
| `*ptr` | Value at the address stored in `ptr` (`age == *ptr`) |

### 5. Modifying the original variable through a pointer
```cpp
int age = 25;
int* ptr = &age;

*ptr = 30; // modifies the original `age` variable

std::cout << age << '\n'; // 30
```

### 6. Why pointer types matter
```cpp
int age = 25;
double salary = 50000.50;
char grade = 'A';

int* agePtr = &age;
double* salaryPtr = &salary;
char* gradePtr = &grade;
```

The pointer's type tells the compiler how to interpret the memory at the pointed-to address.

### 7. Uninitialized pointers and `nullptr`
An uninitialized pointer (`int* ptr;`) holds an indeterminate address—dereferencing it is **undefined behavior**.

Initialize pointers with `nullptr` when they don't point to an object yet, and check before dereferencing:

```cpp
int* ptr = nullptr;

if (ptr != nullptr) { // or: if (ptr)
    std::cout << *ptr << '\n';
}
```

**Safe habit:** Always initialize pointers, and never dereference a null or invalid pointer.

### 8. Passing by pointer to functions
See [lesson12_pointers_basics.cpp](examples/lesson12_pointers_basics.cpp):

```cpp
#include <iostream>

void changeAge(int* ptr) {
    *ptr = 30;
}

int main() {
    int age = 25;
    changeAge(&age);
    std::cout << age << '\n'; // 30
    return 0;
}
```

`main()` passes `&age` (the address), and `changeAge` modifies the original variable via `*ptr`.

### 9. Connection to Qt — `new` and `->`
In Qt you frequently see:

```cpp
QPushButton *button = new QPushButton("Click Me");
button->setText("Hello");
```

| Syntax | Meaning |
|---|---|
| `button` | Pointer storing the dynamically allocated object's address |
| `*button` | Object at that address |
| `button->setText(...)` | Call member function through the pointer |
| `(*button).setText(...)` | Equivalent member-access syntax |

Stack vs. heap, `new`/`delete`, and Qt's parent-child ownership are covered in **B2 — Memory and Ownership**.

### 10. Common mistakes to avoid

| Mistake | Why it's problematic |
|---|---|
| Using an uninitialized pointer | May contain an invalid address |
| Dereferencing `nullptr` | Undefined behavior |
| Dereferencing after object lifetime ends | Dangling pointer |
| Assigning an incompatible pointer type | Type mismatch |
| Treating the pointer as the object itself | A pointer stores an address, not the object's value |

### 11. Practice exercises
Starter file: [lesson12_pointers_practice.cpp](exercises/lesson12_pointers_practice.cpp)

1. **Address explorer:** Print an `int` variable's value, its `&` address, and the address stored in a pointer.
2. **Modify through pointer:** Change an integer from `100` to `200` via a pointer.
3. **Function modification:** Write a function taking `int*` that doubles the original variable.
4. **Pointer types:** Declare `int`, `double`, and `char` variables with matching pointers.
5. **Null pointer:** Initialize an `int*` to `nullptr` and safely check it before dereferencing.

### 12. Lesson recap

| Expression | Meaning |
|---|---|
| `age` | Value |
| `&age` | Address |
| `ptr` | Stored address |
| `*ptr` | Value at stored address |

**Central idea:** A pointer stores an object's memory address, enabling indirect access and modification.

**Next up:** Lesson 13: References in C++ — giving an existing variable another name without working with addresses explicitly, and comparing pointers vs. references in Qt and modern C++.

---

## Lesson 13: References — Another Name for an Existing Variable

Pointers let us access and modify objects indirectly, but require obtaining `&`, storing an address, and dereferencing `*`. **References** let us create an alias for an existing variable without explicit address handling.

### 1. What is a reference?
A **reference** is another name (alias) for an existing variable:

```cpp
int age = 25;
int copy = age; // independent copy
int& ref = age; // alias for the exact same `age` object
```

### 2. Modifying the original through a reference
```cpp
#include <iostream>

int main() {
    int age = 25;
    int& ref = age;

    ref = 30; // modifies `age` directly

    std::cout << age << '\n'; // 30
    std::cout << ref << '\n'; // 30
    return 0;
}
```

### 3. Understanding `&` in context

| Expression | Meaning of `&` |
|---|---|
| `&age` | Address-of operator (obtains memory address) |
| `int& ref` | Reference declaration (declares an alias) |

### 4. Initialization & rebinding rules
- A reference **must** be initialized when declared (`int& ref; // Error`).
- Once bound, a reference **cannot be rebound** to refer to a different variable:

```cpp
int a = 10;
int b = 20;

int& ref = a;
ref = b; // Copies value of b into `a` (does NOT rebind ref to b!)
// Result: a == 20, b == 20; ref still refers to `a`
```

### 5. Pass by value vs. pass by reference
- **Pass by value (`void updateSalary(int salary)`):** receives a copy; caller's variable is unchanged.
- **Pass by reference (`void updateSalary(int& salary)`):** receives an alias to the caller's variable; modifying it changes the original.

### 6. Comparing the three ways to pass data to functions
See [lesson13_references_and_passing.cpp](examples/lesson13_references_and_passing.cpp):

```cpp
void changeByValue(int x)      { x = 100; }   // copy
void changeByPointer(int* x)   { *x = 100; }  // call: changeByPointer(&number);
void changeByReference(int& x) { x = 100; }   // call: changeByReference(number);
```

| Feature | Value | Pointer | Reference |
|---|---|---|---|
| Receives | Copy | Address | Alias |
| Can modify original? | No | Yes | Yes |
| Explicit `&` at call site? | No | Yes | No |
| Can be null? | N/A | Yes (`nullptr`) | No (not as an ordinary valid reference) |
| Must initialize at declaration? | No | No | Yes |

### 7. `const` references (`const T&`)
When a function only needs to **read** a large object (such as `std::string`, vectors, or classes) without copying or modifying it, pass by **`const` reference**:

```cpp
#include <iostream>
#include <string>

void displayName(const std::string& name) {
    // name = "Changed"; // Error: cannot modify through const reference
    std::cout << name << '\n';
}
```

**Modern C++ habit:** Prefer `const T&` for read-only parameters that would be expensive to copy.

### 8. Connection to Qt
Qt APIs frequently pass strings and containers as `const QString&` to avoid copies and prevent accidental modification. At the same time, Qt uses **pointers** for `QObject`-derived objects where identity, heap lifetime, parent-child ownership, or nullability matter.

### 9. Returning references (and the dangling-reference trap)
A function can return a reference to an existing object whose lifetime outlives the call:

```cpp
int& getValue(int& number) {
    return number;
}
```

**Danger:** Never return a reference to a local variable—it is destroyed when the function returns, leaving a **dangling reference** (analogous to a dangling pointer):

```cpp
int& badGetValue() {
    int number = 10;
    return number; // Dangerous: dangling reference!
}
```

### 10. Summary: Pointers vs. references
- A **pointer** is a variable that stores a memory address (can be `nullptr`, can be reassigned, requires `*` to dereference).
- A **reference** is an alias for an existing object (must be initialized, cannot be rebound, used directly like the original variable).

### 11. Practice exercises
Starter file: [lesson13_references_practice.cpp](exercises/lesson13_references_practice.cpp)

1. Create an `int` and a reference, and modify the `int` through the reference.
2. Write a `swap` function using references (`int&`).
3. Write a function taking `const std::string&` and print it.
4. Bind a reference to `a`, assign `b` to the reference, and predict which variable changes before running.
5. Implement `swap` using pointers (`int*`) alongside the reference version and compare the call sites.

**Next up:** Lesson 14: Dynamic Memory Allocation (`new` and `delete`) — why Qt applications often allocate objects with `new`, stack vs. heap memory, object lifetime, and Qt's parent-child memory management.

---

## Lesson 14: Dynamic Memory Allocation — `new` and `delete`

### 1. The problem: Object lifetime beyond a function
Local variables (`int salary = 50000;`) stop existing as soon as their enclosing function finishes. Sometimes we need an object to **outlive** the function that created it, or be created only when a user action occurs (such as a window or widget in Qt).

### 2. Stack memory — automatic storage duration
Local variables normally have **automatic storage duration** (commonly called stack memory):

```cpp
void calculate() {
    int result = 100;
} // `result` is destroyed automatically here
```

Because `result` ceases to exist when `calculate()` returns, returning a pointer or reference to it is dangerous.

### 3. Heap memory — dynamic storage duration (`new`)
Use `new` when an object needs **dynamic lifetime**:

```cpp
int* ptr = new int(25);
```

- `new int(25)` dynamically allocates an `int` initialized to `25` and returns its address.
- `ptr` (a local pointer variable) stores that address.

**Key distinction:** When `ptr` goes out of scope, `ptr` disappears, but the dynamically allocated integer **does not** automatically get destroyed—managing its lifetime is your responsibility.

### 4. Accessing dynamically allocated objects
```cpp
#include <iostream>

int main() {
    int* ptr = new int(25);
    std::cout << *ptr << '\n'; // 25

    *ptr = 50;
    std::cout << *ptr << '\n'; // 50

    delete ptr;
    ptr = nullptr;
    return 0;
}
```

### 5. Releasing memory with `delete`
Lifecycle for manually managed dynamic objects:
1. **Allocate:** `int* ptr = new int(25);`
2. **Use:** `*ptr = 50;`
3. **Release:** `delete ptr;` (destroys the allocated object and frees its storage—does *not* destroy the pointer variable `ptr`)
4. **Clear the pointer:** `ptr = nullptr;` (prevents accidental dereference through this pointer; note it does not clear any *other* pointers holding the old address)

### 6. Memory leaks
If a function allocates with `new` and returns without `delete` (and without transferring ownership):

```cpp
void createObjects() {
    int* ptr = new int(100);
} // `ptr` disappears; the allocated int remains stranded -> memory leak
```

Repeated leaks exhaust memory in long-running desktop applications.

### 7. Dynamic arrays (`new[]` and `delete[]`)
When the size is known only at runtime (see [lesson14_dynamic_memory.cpp](examples/lesson14_dynamic_memory.cpp)):

```cpp
int* salaries = new int[size];
// ... use salaries[i] ...
delete[] salaries;
salaries = nullptr;
```

**Matching allocation and deallocation:**

| Allocation | Release |
|---|---|
| `new int` / `new int(25)` | `delete ptr;` |
| `new int[size]` | `delete[] ptr;` |

Never mix `new` with `delete[]` or `new[]` with `delete`.

### 8. Stack vs. heap comparison

| Feature | Stack / automatic storage | Heap / dynamic storage |
|---|---|---|
| Allocation | Automatic | Explicit (`new`) |
| Lifetime | Tied to scope | Until released or destroyed by an owner |
| Cleanup | Automatic | Must be managed |
| Typical use | Local variables | Objects needing dynamic lifetime or runtime size |

Heap allocation is not automatically faster or better—use it only when lifetime or size requires it.

### 9. Modern C++ approach: Smart pointers & RAII
Manual `new`/`delete` is error-prone at scale. Modern C++ prefers **RAII (Resource Acquisition Is Initialization)** via smart pointers such as `std::unique_ptr` (`<memory>`):

```cpp
#include <iostream>
#include <memory>

int main() {
    std::unique_ptr<int> ptr = std::make_unique<int>(25);

    std::cout << *ptr << '\n'; // 25
    *ptr = 50;
    std::cout << *ptr << '\n'; // 50

    return 0; // automatically destroyed when `ptr` goes out of scope
}
```

### 10. Connection to Qt — parent-child ownership
```cpp
#include <QApplication>
#include <QPushButton>
#include <QWidget>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    QPushButton* button = new QPushButton("Click Me", &window);

    window.show();
    return app.exec();
}
```

Passing `&window` sets `window` as the `QObject` parent of `button`. When `window` is destroyed, Qt automatically destroys its child objects—so you don't manually `delete button;`. (An unparented `QObject` still needs an explicit owner or cleanup strategy.)

### 11. Common mistakes

| Mistake | Why it's dangerous |
|---|---|
| Forgetting `delete` on manually owned memory | Memory leak |
| Using `delete` instead of `delete[]` on an array | Undefined behavior |
| Dereferencing a pointer after `delete` | Undefined behavior (dangling pointer) |
| Deleting the same object twice | Undefined behavior (double free) |
| Manually deleting a Qt child and using a stale pointer | Dangling pointer |
| Using raw `new` when automatic lifetime works | Unnecessary complexity and leak risk |

### 12. Practice exercises
Starter file: [lesson14_dynamic_memory_practice.cpp](exercises/lesson14_dynamic_memory_practice.cpp)

1. **Dynamic integer:** Allocate an `int(100)` with `new`, print it, update it to `200`, print again, and release it with `delete` + `nullptr`.
2. **Dynamic array:** Ask the user for a count, allocate `new int[size]`, read the numbers, print their sum, and release with `delete[]`.
3. **Memory leak investigation:** Trace `void createNumber() { int* ptr = new int(50); }` and explain why memory leaks when it returns.
4. **Qt ownership:** Create a `QWidget` with two dynamically allocated child `QPushButton`s (`&window` parent) in a Qt Widgets project and observe destruction when the window closes.

### 13. Lesson recap

| Concept | Meaning |
|---|---|
| Stack / automatic storage | Objects with scope-bound automatic lifetime |
| Heap / dynamic storage | Dynamically allocated objects |
| `new` / `delete` | Create and destroy a single dynamic object |
| `new[]` / `delete[]` | Create and release a dynamic array |
| Memory leak | Dynamic memory left unfreed with no owner/handle |
| Smart pointer (`std::unique_ptr`) | RAII owner that automatically deletes on scope exit |
| Qt parent-child | Parent `QObject` destroys its children automatically |

**Next up:** Lesson 15: Stack vs. Heap, Object Lifetime, and Dangling Pointers — why objects get destroyed when functions return and how lifetime bugs explain real Qt crashes.

---

## Lesson 15: Stack vs. Heap, Object Lifetime, and Dangling Pointers

### 1. The problem: An object can disappear while a pointer still exists
If an object is destroyed while a pointer still holds its address, the pointer becomes a **dangling pointer**—it holds an address whose object no longer exists.

### 2. What is object lifetime?
**Object lifetime** is the period during which an object exists as a valid object in your program. For ordinary local variables, lifetime is tied to the enclosing **scope** (**automatic storage duration**):

```cpp
void calculate() {
    int number = 100;
    std::cout << number << '\n';
} // `number`'s lifetime ends here (and its destructor runs if it has one)
```

### 3. Stack memory and nested scopes
Automatic local variables are commonly stored on the stack and are cleaned up automatically when their block exits:

```cpp
int main() {
    int age = 25;

    {
        int salary = 50000;
    } // `salary` is destroyed here

    // `age` still exists here; `salary` does not.
    return 0;
}
```

### 4. Heap memory: Dynamically controlled lifetime
With `new`, the **pointer variable** (`ptr`) can have automatic storage duration while the **allocated object** has dynamic storage duration (see [lesson15_lifetime_and_dangling.cpp](examples/lesson15_lifetime_and_dangling.cpp)):

```cpp
#include <iostream>

int* createNumber() {
    int* ptr = new int(100);
    return ptr; // `ptr` ends, but the dynamically allocated int stays alive
}

int main() {
    int* result = createNumber();
    std::cout << *result << '\n'; // 100

    delete result;
    result = nullptr;
    return 0;
}
```

**Principle:** A dynamically allocated object's lifetime is **not** automatically tied to the scope of the pointer holding its address.

### 5. Dangling pointers
Dereferencing a pointer after its target object has been destroyed causes **undefined behavior** (crash, garbage data, or silently appearing to work):

```cpp
int* ptr = new int(100);
delete ptr;        // target object is destroyed
// std::cout << *ptr; // Dangerous: dangling pointer!

ptr = nullptr;     // clear this pointer so `if (ptr != nullptr)` guards it
```

Note: setting one pointer to `nullptr` does not clear other copies of that address.

### 6. Returning the address or reference of a local variable
Never return `&local` or a reference to a local variable—its lifetime ends as soon as the function returns:

```cpp
// Dangerous: both return dangling handles to destroyed locals
int* badPtr() {
    int number = 100;
    return &number;
}

int& badRef() {
    int number = 100;
    return number;
}
```

**Fix:** Return by value (`int createNumber() { return 100; }`), or use dynamic allocation with clear ownership (such as a smart pointer) when dynamic lifetime is genuinely needed.

### 7. Use-after-free
Accessing an object after it has been destroyed (`delete ptr; *ptr = 1000;`) is called **use-after-free**. Because the allocator may reuse that memory for another object, stale pointers can corrupt unrelated data and cause hard-to-reproduce crashes.

### 8. Storage duration comparison

| Property | Automatic storage ("stack") | Dynamic storage ("heap") |
|---|---|---|
| Creation | Automatic | Explicit allocation (`new`, etc.) |
| Lifetime | Usually ends when scope exits | Ends when destroyed / released by owner |
| Cleanup | Automatic | Requires an ownership/cleanup strategy |
| Typical example | `int age = 25;` | `new int(25)` |
| Common danger | Returning address/reference to local | Memory leak, use-after-free |

*(Note: C++ formally specifies storage duration and object lifetime; stack and heap are common implementation models.)*

### 9. How Qt uses object lifetime and ownership
```cpp
QWidget window;
QPushButton* button = new QPushButton("Click Me", &window);
```
`window` has automatic storage duration and owns the child `button` via Qt's parent-child hierarchy. When `window` is destroyed, Qt destroys `button` automatically.

**Caution:** If you manually `delete button;`, Qt removes it from `window`'s children, but your local `button` pointer becomes dangling unless cleared. Qt also provides `QPointer` for `QObject`-derived types, which automatically becomes null when the tracked object is destroyed (covered in **B2 — Memory and Ownership**).

### 10. Ownership matters more than raw pointer syntax
A raw pointer says *where* an object is, not *who owns it* or *when it dies*. In modern C++, prefer explicit ownership such as `std::unique_ptr`:

```cpp
std::unique_ptr<int> number = std::make_unique<int>(100);
```

Smart pointers (`std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`) and Qt's `QObject` parent-child ownership / `QPointer` are covered in depth in [B2 — Memory and Ownership](../../PART_B_Intermediate/B2_Memory_and_Ownership/reading.md).

### 11. Practice exercises
Starter file: [lesson15_lifetime_practice.cpp](exercises/lesson15_lifetime_practice.cpp)

1. **Scope and lifetime:** Predict which variables (`a`, `b`, `c`) are alive at each point in the nested-scope snippet.
2. **Find the bug:** Explain why returning `&value` from `createValue()` is dangerous.
3. **Dangling pointer:** Identify and fix the `delete ptr; std::cout << *ptr;` bug.
4. **Lifetime comparison:** Create one local `int` and one dynamic `int` in a function and explain which survives after returning.
5. **Qt ownership:** Create a `QWidget` with three child `QPushButton`s in a Qt Widgets project and observe child destruction when the parent closes.

### 12. Lesson recap

| Concept | Meaning |
|---|---|
| Object lifetime | Period during which an object exists |
| Automatic storage | Lifetime managed automatically by scope |
| Dynamic storage | Lifetime controlled by allocation and ownership |
| Dangling pointer | Pointer referencing an object whose lifetime ended |
| Memory leak | Allocated memory not released |
| Use-after-free | Accessing an object after its lifetime ended |
| Ownership | Responsibility for an object's lifetime and destruction |
| Qt parent-child | Qt mechanism where parent `QObject` destroys children |

**Next up:** Lesson 16: `struct` and `class` — Organizing Data and Behavior (continued in [A4 — Classes and Signals/Slots](../A4_Classes_and_Signals_Slots/reading.md)).

---

## Connect it
Ask yourself:
1. Which C++ or Qt concept does this build on?
2. What real application would need this?
3. When would this approach be unnecessary or risky?
4. Which similar concept could be confused with it?

## Test it
Answer the checkpoint questions without looking at the reading. Do not reveal solutions to yourself until you have attempted all questions.
