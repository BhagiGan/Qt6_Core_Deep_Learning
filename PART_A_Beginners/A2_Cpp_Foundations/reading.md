# A2 Cpp Foundations

## Lesson 1: Variables and Data Types

### 1. The problem before variables
Imagine building a shopping application where a customer adds three products to their cart:
- 2 keyboards
- 3 mice
- Total price: ₹2,499.50

Without a way to store information, a program could calculate something, but it couldn't reliably retain that result for later use. We need a mechanism that lets us:
- Store information.
- Retrieve it later.
- Change it when necessary.
- Give it a meaningful name.

This leads to the idea of a **variable**.

### 2. What is a variable?
A variable is a named storage location that allows a program to hold and use a value.

```cpp
int quantity = 5;
```

Think of it as a named box:

| Component | Meaning |
|---|---|
| `int` | Type of information we want to store |
| `quantity` | Name we use to access it |
| `=` | Assign the initial value |
| `5` | Value stored |

We can now refer to `quantity` throughout our program instead of repeatedly writing `5`, and update it later:

```cpp
int quantity = 5;
quantity = 10; // value changed from 5 to 10
```

### 3. Why do data types exist?
Consider these values:

| Value | What it represents |
|---|---|
| `25` | Number of products |
| `25.50` | Product price |
| `'A'` | A single character |
| `true` | Whether payment succeeded |

These values represent different kinds of information. The computer needs to know how to interpret them, what operations make sense, and how much storage to allocate.

Our first four C++ data types:

| Data type | Stores | Example |
|---|---|---|
| `int` | Whole numbers (integers) | `42` |
| `double` | Decimal values | `42.75` |
| `char` | Single character | `'G'` |
| `bool` | Logical value (`true` or `false`) | `true` |

### 4. Why `int` and `double` are different
```cpp
int productCount = 25;
double productPrice = 25.50;
```

- **Why not use `int` for both?**
  An `int` only stores whole numbers. Writing `int price = 25.50;` drops the fractional part (`25`), losing information.
- **Why not use `double` for everything?**
  Product counts represent discrete quantities (you cannot order `2.7` keyboards). Using `int` expresses intent and prevents fractional values from being treated as valid whole-number counts.

**Key principle:** Choose a data type based on *what the value represents*, not merely what value happens to be stored today.

### 5. Declaration vs. initialization vs. assignment
- **Declaration:** Creating a variable and telling C++ its type and name (no usable initial value given yet).
  ```cpp
  int age;
  ```
- **Initialization:** Giving a variable its initial value when it is created.
  ```cpp
  int age = 22;
  ```
- **Assignment:** Changing the value of an already existing variable.
  ```cpp
  age = 23;
  ```

> **Note:** Don't declare the same variable name twice in the same scope (for example, `int age;` followed by `int age = 22;` in the same block). Each snippet above illustrates its concept independently.

### 6. First program
See [lesson1_variables_and_types.cpp](examples/lesson1_variables_and_types.cpp):

```cpp
#include <iostream>

int main() {
    int quantity = 5;
    double price = 99.50;
    char grade = 'A';
    bool isAvailable = true;

    std::cout << "Quantity: " << quantity << '\n';
    std::cout << "Price: " << price << '\n';
    std::cout << "Grade: " << grade << '\n';
    std::cout << "Available: " << isAvailable << '\n';

    return 0;
}
```

| Code | Why it's there |
|---|---|
| `#include <iostream>` | Gives us input/output facilities such as `std::cout` |
| `int main()` | Entry point where execution begins |
| `int quantity = 5;` | Creates a whole-number variable |
| `std::cout` | Sends information to the console |
| `<<` | Inserts information into the output stream |
| `'\n'` | Moves output to a new line |
| `return 0;` | Indicates successful completion of `main` |

**Expected output:**
```text
Quantity: 5
Price: 99.5
Grade: A
Available: 1
```

Why does `true` display as `1`? By default, `bool` values print numerically (`true` → `1`, `false` → `0`).

### 7. Practice exercise
Starter file: [lesson1_employee_info.cpp](exercises/lesson1_employee_info.cpp)

- **Challenge:** Employee information (age as integer, salary as decimal, initial as character, active status as boolean), printed on separate lines with meaningful variable names.
- **Rules:** Write from memory without copying the example, build and run it, and inspect any compiler errors yourself first.

**Next up:** Variable naming, constants, and how data is actually stored in memory.

---

## Lesson 2: Variable Naming, Constants & Memory

### 1. The problem: Programs become difficult to understand
Consider this code:

```cpp
int a = 45000;
int b = 12;
int c = a * b;
```

The computer understands it perfectly, but another developer cannot tell:
- What `a` and `b` represent.
- Why they are being multiplied.
- What `c` represents.

The problem isn't the computer—it's that **the code doesn't communicate its intention to humans**.

### 2. Meaningful variable names
Rewrite the code to explain itself:

```cpp
int monthlySalary = 45000;
int months = 12;
int annualSalary = monthlySalary * months;
```

Good variable names reduce the mental effort required to read and maintain code.

#### Naming rules in C++
Variable names:
- Can contain letters, numbers, and underscores.
- Cannot start with a number.
- Cannot contain spaces.
- Are case-sensitive.
- Cannot use reserved keywords such as `int`, `class`, or `return`.

**Valid:**
```cpp
int age;
int employeeAge;
int employee_age;
int age2;
```

**Invalid:**
```cpp
int 2age;
int employee age;
int return;
```

#### Case sensitivity & camelCase
C++ treats uppercase and lowercase letters as distinct (`employeeAge` and `employeeage` are two different variables). This lets us use conventions such as `camelCase`:

```cpp
int totalPrice;
int customerAge;
int numberOfProducts;
```

### 3. A new problem: What if a value must never change?
Suppose your program calculates tax using:

```cpp
double taxRate = 0.18;
```

If somewhere later you write `taxRate = 0.25;` by mistake, the program silently uses the wrong tax rate. Values that are meant to stay fixed after initialization should be protected by the compiler.

### 4. `const` — values that must not change
`const` tells C++ that a variable cannot be modified after initialization (preventing accidental modification):

```cpp
const double taxRate = 0.18;
double price = 1000;
double tax = price * taxRate;

// taxRate = 0.25; // Compiler error
```

Real-world examples:

```cpp
const int maxLoginAttempts = 3;
const double pi = 3.14159265359;
const int daysInWeek = 7;
const int screenWidth = 1920;
```

Use `const` whenever a variable should not change after initialization.

### 5. What actually happens when we create a variable?
When you write:

```cpp
int age = 25;
```

Conceptually:
1. The program needs storage for an integer.
2. Memory is reserved for that object according to its type and lifetime.
3. The value `25` is placed there.
4. Your program refers to that object through the name `age`.

While source code uses names like `age`, computer memory works with addresses:

| What you see in C++ | What the computer deals with |
|---|---|
| `age` | An object occupying memory |
| `25` | A value represented in memory |
| `age = 30` | An operation that changes the stored value |
| `&age` | The address of the object |

### 6. A quick look at memory addresses
See [lesson2_memory_address.cpp](examples/lesson2_memory_address.cpp):

```cpp
#include <iostream>

int main() {
    int age = 25;

    std::cout << age << '\n';
    std::cout << &age << '\n';

    return 0;
}
```

Example output (your address will differ):
```text
25
0x7ffd32ab12cc
```

- `age` gives the **value** stored in the variable.
- `&age` gives the **memory address** where that variable is located.

### 7. Putting everything together
See [lesson2_naming_and_const.cpp](examples/lesson2_naming_and_const.cpp):

```cpp
#include <iostream>

int main() {
    const int monthsInYear = 12;

    int monthlySalary = 30000;
    int yearlySalary = monthlySalary * monthsInYear;

    std::cout << "Monthly salary: " << monthlySalary << '\n';
    std::cout << "Yearly salary: " << yearlySalary << '\n';

    return 0;
}
```

Notice how `monthsInYear` is named clearly and protected with `const` rather than leaving a bare `12` in the calculation.

### 8. Key takeaways
- **Variables:** Store values your program needs.
- **Meaningful names:** Make code understandable to humans.
- **`const`:** Prevents accidental modification of a value after initialization.
- **Memory:** Variables represent objects stored in memory, and those objects have addresses.
- **`&`:** In this context, obtains the memory address of a variable.

**Progression:** Variables (Done) → Naming & `const` (Done) → Operators (Next)

**Next up:** Operators — how programs perform calculations, comparisons, and make decisions using data.

---

## Lesson 3: Operators in C++

Storing information with variables is only the first step. A program must also manipulate that data—calculating totals, comparing values, checking eligibility, and combining conditions—using **operators**.

### 1. Arithmetic operators — doing calculations
If one keyboard costs ₹1,500 and you purchase 3 keyboards:

```cpp
int price = 1500;
int quantity = 3;
int total = price * quantity;
```

| Operator | Meaning | Example |
|---|---|---|
| `+` | Addition | `10 + 5` → `15` |
| `-` | Subtraction | `10 - 5` → `5` |
| `*` | Multiplication | `10 * 5` → `50` |
| `/` | Division | `10 / 5` → `2` |
| `%` | Remainder | `10 % 3` → `1` |

#### Integer division
When both operands are integers, C++ performs integer division and discards the fractional part:

```cpp
int a = 10;
int b = 3;
std::cout << a / b; // 3 (not 3.333333)
```

To keep the fractional part, use floating-point operands:

```cpp
double a = 10.0;
double b = 3.0;
std::cout << a / b; // 3.33333...
```

The data types of the operands determine how the operation behaves and what type of result is produced.

### 2. The remainder operator (`%`)
`%` gives the remainder of integer division (for example, dividing 17 chocolates among 5 people leaves 2):

```cpp
int remainder = 17 % 5;
std::cout << remainder; // 2
```

A common use is checking whether a number is even or odd:

```cpp
int number = 8;
if (number % 2 == 0) {
    std::cout << "Even";
}
```

| Number | `number % 2` | Result |
|---|---|---|
| `4` | `0` | Even |
| `7` | `1` | Odd |
| `12` | `0` | Even |
| `19` | `1` | Odd |

### 3. Assignment operators
Instead of repeating the variable name on both sides (`score = score + 50;`), C++ provides compound assignment operators:

| Normal expression | Short form |
|---|---|
| `x = x + 5` | `x += 5` |
| `x = x - 5` | `x -= 5` |
| `x = x * 5` | `x *= 5` |
| `x = x / 5` | `x /= 5` |
| `x = x % 5` | `x %= 5` |

```cpp
int score = 100;
score += 50; // 150
score -= 20; // 130
score *= 2;  // 260
```

### 4. Increment and decrement operators
To add or subtract `1`:

| Expression | Meaning |
|---|---|
| `x++` | Increase `x` by `1` (postfix) |
| `x--` | Decrease `x` by `1` (postfix) |
| `++x` | Increase `x` by `1` (prefix) |
| `--x` | Decrease `x` by `1` (prefix) |

As standalone statements, `x++` and `++x` both increase `x` by `1`:

```cpp
int visitors = 10;
visitors++;
visitors++;
visitors--;
std::cout << visitors; // 11
```

#### Prefix vs. postfix inside larger expressions
- **Postfix (`x++`):** Use the current value first, then increment.
- **Prefix (`++x`):** Increment first, then use the new value.

```cpp
int x = 5;
int a = x++; // a gets 5, then x becomes 6
```

```cpp
int x = 5;
int a = ++x; // x becomes 6 first, then a gets 6
```

Avoid putting increment operators inside complicated expressions until the behavior is second nature.

### 5. Comparison operators — asking questions
Calculations produce numeric results; comparisons produce a boolean (`true` or `false`).

| Operator | Meaning | Example |
|---|---|---|
| `==` | Equal to | `5 == 5` |
| `!=` | Not equal to | `5 != 3` |
| `>` | Greater than | `10 > 5` |
| `<` | Less than | `3 < 8` |
| `>=` | Greater than or equal to | `18 >= 18` |
| `<=` | Less than or equal to | `10 <= 12` |

```cpp
int stock = 5;
std::cout << (stock > 0); // prints 1 (true)

int emptyStock = 0;
std::cout << (emptyStock > 0); // prints 0 (false)
```

### 6. Common trap: `=` vs. `==`
- `=` **assigns** a value (`x = 10;` changes `x`).
- `==` **compares** two values (`x == 10;` asks whether `x` equals `10`).

```cpp
int password = 1234;
password == 1234; // asks: is password equal to 1234?
password = 1234;  // assigns 1234 to password
```

### 7. Logical operators — combining multiple questions

#### AND (`&&`) — both conditions must be true
```cpp
bool correctUsername = true;
bool correctPassword = true;
bool loginSuccess = correctUsername && correctPassword;
```

| Username | Password | `&&` result |
|---|---|---|
| True | True | True |
| True | False | False |
| False | True | False |
| False | False | False |

#### OR (`||`) — at least one condition must be true
```cpp
bool isMember = false;
bool hasCoupon = true;
bool discountEligible = isMember || hasCoupon;
```

| Member | Coupon | <code>&#124;&#124;</code> result |
|---|---|---|
| True | True | True |
| True | False | True |
| False | True | True |
| False | False | False |

#### NOT (`!`) — reverses a boolean value
```cpp
bool doorLocked = true;
bool canEnter = !doorLocked; // false
```

| Original | `!` result |
|---|---|
| True | False |
| False | True |

### 8. Real-world example: purchase eligibility
See [lesson3_purchase_eligibility.cpp](examples/lesson3_purchase_eligibility.cpp):

```cpp
#include <iostream>

int main() {
    int stock = 5;
    double walletBalance = 2500.0;
    double itemPrice = 1500.0;

    bool itemAvailable = stock > 0;
    bool canAfford = walletBalance >= itemPrice;
    bool canPurchase = itemAvailable && canAfford;

    std::cout << "Item available: " << itemAvailable << '\n';
    std::cout << "Can afford: " << canAfford << '\n';
    std::cout << "Can purchase: " << canPurchase << '\n';

    return 0;
}
```

Output:
```text
Item available: 1
Can afford: 1
Can purchase: 1
```

If `stock` becomes `0`, `itemAvailable` becomes `false`, so `canPurchase` becomes `false` even if `canAfford` is `true`.

### 9. Operators cheat sheet

| Category | Operators | Purpose |
|---|---|---|
| Arithmetic | `+ - * / %` | Perform calculations |
| Assignment | `=` | Assign a value |
| Compound assignment | `+= -= *= /= %=` | Modify existing values |
| Increment / decrement | `++ --` | Add or subtract `1` |
| Comparison | `== != > < >= <=` | Compare values |
| Logical | <code>&& &#124;&#124; !</code> | Combine or reverse conditions |

### 10. Check your understanding
Make sure you can explain:
- Why `10 / 3` with integers produces `3`.
- Why `%` is useful for checking even and odd numbers.
- Why `score += 10` is equivalent to `score = score + 10`.
- The difference between `++x` and `x++`.
- Why `=` and `==` are fundamentally different.
- When to use `&&` instead of `||`.
- What `!` does to a boolean value.

**Next up:** Input and output — making programs interact with users using `std::cin` and `std::cout`.

---

## Lesson 4: Input and Output in C++

Hardcoding values like `int age = 25;` means you have to edit and recompile code whenever inputs change. Real applications communicate with users at runtime through two fundamental operations:
- **Output:** Program → User (`std::cout`)
- **Input:** User → Program (`std::cin`, `std::getline`)

### 1. Output — `std::cout`
`std::cout` is the standard output stream, typically connected to the console. The `<<` operator inserts values into the output stream in order, and can be chained:

```cpp
#include <iostream>

int main() {
    int age = 22;
    double salary = 25000.50;

    std::cout << "Hello" << " " << "World\n";
    std::cout << "Age: " << age << '\n';
    std::cout << "Salary: " << salary << '\n';

    return 0;
}
```

### 2. Input — `std::cin`
`std::cin` reads from the standard input stream, and `>>` extracts input into a variable:

```cpp
#include <iostream>

int main() {
    int age;

    std::cout << "Enter your age: ";
    std::cin >> age;

    std::cout << "Your age is " << age << '\n';

    return 0;
}
```

Flow when the user enters `24`:
1. Program displays `Enter your age: `
2. User types `24` and presses Enter
3. `std::cin >> age` parses and stores `24` in `age`
4. `std::cout` prints `Your age is 24`

### 3. Receiving multiple values
You can read values one by one or chain extractions in a single statement:

```cpp
int age;
double salary;

std::cin >> age >> salary;
```

If the user enters `25 35000.50`, C++ extracts `25` into `age` and `35000.50` into `salary` in order.

### 4. A problem with `std::cin` — spaces
`std::cin >> name` reads a whitespace-delimited token—it stops at the first space, tab, or newline:

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name;

    std::cout << "Enter your name: ";
    std::cin >> name; // Entering "Bhagiradh Ganesh" only reads "Bhagiradh"

    std::cout << "Hello, " << name << '\n';

    return 0;
}
```

### 5. Reading complete lines — `std::getline()`
To read everything up to the newline created by pressing Enter (without storing the newline itself), use `std::getline()`:

```cpp
#include <iostream>
#include <string>

int main() {
    std::string fullName;

    std::cout << "Enter your full name: ";
    std::getline(std::cin, fullName);

    std::cout << "Hello, " << fullName << '\n';

    return 0;
}
```

| Method | Best use |
|---|---|
| `std::cin >> value` | Numbers, single words, whitespace-delimited values |
| `std::getline(std::cin, text)` | Full names, sentences, addresses, text containing spaces |

### 6. Common bug — mixing `std::cin >>` and `std::getline()`
If you read a number with `std::cin >> age` and then immediately call `std::getline(std::cin, fullName)`, `getline()` appears to skip input:
1. After typing `25` and pressing Enter, the input stream contains `25\n`.
2. `std::cin >> age` extracts `25` and leaves the `\n` in the stream.
3. `std::getline()` sees that leftover `\n` immediately and reads an empty line.

**Fix:** Discard leftover characters up to the newline using `std::cin.ignore()` (requires `<limits>`). See [lesson4_cin_and_getline.cpp](examples/lesson4_cin_and_getline.cpp):

```cpp
#include <iostream>
#include <limits>
#include <string>

int main() {
    int age;
    std::string fullName;

    std::cout << "Enter age: ";
    std::cin >> age;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Enter full name: ";
    std::getline(std::cin, fullName);

    std::cout << "Age: " << age << '\n';
    std::cout << "Name: " << fullName << '\n';

    return 0;
}
```

- **Root cause:** Leftover `\n` in the input stream.
- **Solution:** Clear up to `\n` before calling `std::getline()`.

### 7. Output formatting — `'\n'` vs. `std::endl`

| | `'\n'` | `std::endl` |
|---|---|---|
| New line | Yes | Yes |
| Flushes output buffer | No, not by itself | Yes |
| Performance | Preferable for ordinary output | Can be slower if used excessively |

Flushing forces buffered output to be written immediately. For routine output, prefer `'\n'`.

### 8. Complete example — employee information program
See [lesson4_employee_input.cpp](examples/lesson4_employee_input.cpp):

```cpp
#include <iostream>
#include <string>

int main() {
    std::string employeeName;
    int employeeAge;
    double employeeSalary;

    std::cout << "Enter employee name: ";
    std::getline(std::cin, employeeName);

    std::cout << "Enter employee age: ";
    std::cin >> employeeAge;

    std::cout << "Enter employee salary: ";
    std::cin >> employeeSalary;

    std::cout << "\n--- Employee Details ---\n";
    std::cout << "Name: " << employeeName << '\n';
    std::cout << "Age: " << employeeAge << '\n';
    std::cout << "Salary: " << employeeSalary << '\n';

    return 0;
}
```

Sample interaction:
```text
Enter employee name: Bhagiradh Ganesh
Enter employee age: 24
Enter employee salary: 35000

--- Employee Details ---
Name: Bhagiradh Ganesh
Age: 24
Salary: 35000
```

### 9. Key takeaways
- `std::cout` + `<<` — output insertion (program → user)
- `std::cin` + `>>` — whitespace-delimited input extraction (user → program)
- `std::getline()` — reads a complete line including spaces
- `std::cin.ignore(...)` — discards leftover characters (such as `\n`) before `std::getline()`
- `'\n'` vs. `std::endl` — `'\n'` writes a newline without forcing a buffer flush

**Next up:** Decision making with `if`, `else if`, and `else` — teaching your program how to choose what to do.

---

## Lesson 5: Decision Making — `if`, `else if`, `else`

### 1. The problem: Programs need to make decisions
Sequential statements execute one after another regardless of state. Real programs must choose between actions depending on the situation—for example, a banking app must either allow or reject a withdrawal based on the balance, never both.

### 2. Conditional statements
Just like asking *"Is my age >= 18?"* before entering a movie theatre, programs need a way to execute a block of code only when a condition is satisfied.

### 3. The `if` statement
Executes a block of code only when `condition` evaluates to `true`:

```cpp
#include <iostream>

int main() {
    int age = 20;

    if (age >= 18) {
        std::cout << "You are eligible.\n";
    }

    return 0;
}
```

If `age` is `20`, `age >= 18` is `true` and the message prints. If `age` is `15`, the block is skipped.

### 4. Handling the false case — `else`
Use `else` to run an alternative block when the `if` condition is `false`:

```cpp
#include <iostream>

int main() {
    int age = 16;

    if (age >= 18) {
        std::cout << "You are eligible.\n";
    } else {
        std::cout << "You are not eligible.\n";
    }

    return 0;
}
```

| Condition | What happens |
|---|---|
| `age >= 18` is `true` | `if` block executes |
| `age >= 18` is `false` | `else` block executes |

Only one of the two blocks executes. `else` has no condition—it handles everything not covered by `if`.

### 5. Multiple branches — `else if`
Consider an exam grading scale:

| Marks | Grade |
|---|---|
| 90 and above | A |
| 75–89 | B |
| 60–74 | C |
| Below 60 | Fail |

Chain mutually exclusive branches with `else if`:

```cpp
#include <iostream>

int main() {
    int marks = 82;

    if (marks >= 90) {
        std::cout << "Grade A\n";
    } else if (marks >= 75) {
        std::cout << "Grade B\n";
    } else if (marks >= 60) {
        std::cout << "Grade C\n";
    } else {
        std::cout << "Fail\n";
    }

    return 0;
}
```

C++ evaluates conditions from top to bottom. Once it finds the first `true` condition (`marks >= 75` for `82`), it executes that block and skips the rest of the chain.

### 6. Why condition order matters
Checking broader ranges first breaks the logic:

```cpp
int marks = 95;

if (marks >= 60) {        // 95 >= 60 is true -> prints Grade C and stops!
    std::cout << "Grade C\n";
} else if (marks >= 75) {
    std::cout << "Grade B\n";
} else if (marks >= 90) {
    std::cout << "Grade A\n";
}
```

Check the most restrictive/highest ranges first (`>= 90`, then `>= 75`, then `>= 60`, then `else`).

### 7. Combining conditions with `&&` and `||`
```cpp
int stock = 5;
double balance = 1000;
double price = 750;

if (stock > 0 && balance >= price) {
    std::cout << "Purchase successful!\n";
} else {
    std::cout << "Purchase failed!\n";
}
```

Because `&&` is used, both `stock > 0` and `balance >= price` must be `true` for the purchase to succeed.

### 8. Common trap: `=` vs. `==`
- `age = 18` **assigns** `18` to `age` (and evaluates to `18`, which is non-zero / truthy!).
- `age == 18` **compares** whether `age` equals `18`.

```cpp
if (age == 18) { // Correct: compares
    // ...
}
```

### 9. Common trap: stray semicolon after `if`
```cpp
// Incorrect: semicolon terminates the if immediately!
if (age >= 18); {
    std::cout << "Eligible\n"; // Always executes!
}

// Correct:
if (age >= 18) {
    std::cout << "Eligible\n";
}
```

### 10. Example: bank withdrawal decision
See [lesson5_withdrawal_decision.cpp](examples/lesson5_withdrawal_decision.cpp):

```cpp
#include <iostream>

int main() {
    int balance = 5000;
    int withdrawal = 3000;

    if (withdrawal <= balance) {
        balance = balance - withdrawal;
        std::cout << "Withdrawal successful!\n";
        std::cout << "Remaining balance: " << balance << '\n';
    } else {
        std::cout << "Insufficient balance!\n";
    }

    return 0;
}
```

Output:
```text
Withdrawal successful!
Remaining balance: 2000
```

### 11. Summary & mental model

| Concept | Purpose |
|---|---|
| `if` | Execute code when a condition is true |
| `else` | Execute when preceding conditions are false |
| `else if` | Check an alternative condition |
| `&&` | All conditions must be true |
| <code>&#124;&#124;</code> | At least one condition must be true |
| `==` | Compare equality |
| `=` | Assign a value |

```cpp
if (condition) {
    // True path
} else if (anotherCondition) {
    // Alternative true path
} else {
    // None of the above
}
```

### 12. Practice exercise
Starter file: [lesson5_age_category.cpp](exercises/lesson5_age_category.cpp)

- **Challenge:** Ask the user for their age with `std::cin`, then classify it using `if`, `else if`, and `else`:
  - Age `18` or above → `Adult`
  - Age `13–17` → `Teenager`
  - Below `13` → `Child`
- Write it yourself from memory rather than copying the examples.

**Next up:** Lesson 6: Loops (`for`, `while`, `do-while`) — how programs repeat actions without writing the same code over and over.

---

## Lesson 6: Loops — `for`, `while`, and `do-while`

### 1. The problem: Repeating instructions
Writing the same statement 100 or 1,000,000 times by hand is slow, hard to maintain, and error-prone. Computers excel at repetition—we use **loops** to execute a block of code repeatedly while a condition is satisfied.

### 2. What is a loop?
A loop checks a stopping condition and keeps repeating a block of code until that condition tells it to stop. C++ provides three commonly used loops:
1. `while`
2. `do-while`
3. `for`

### 3. The `while` loop
Checks the condition **before** each iteration:

```cpp
#include <iostream>

int main() {
    int number = 1;

    while (number <= 5) {
        std::cout << number << '\n';
        number++;
    }

    return 0;
}
```

Output:
```text
1
2
3
4
5
```

### 4. Execution trace & infinite loops

| Iteration | `number` | `number <= 5` | Action |
|---|---|---|---|
| 1 | `1` | True | Print `1`, increment |
| 2 | `2` | True | Print `2`, increment |
| 3 | `3` | True | Print `3`, increment |
| 4 | `4` | True | Print `4`, increment |
| 5 | `5` | True | Print `5`, increment |
| 6 | `6` | False | Exit |

If you forget `number++`, `number` stays `1`, `number <= 5` stays true forever, and you get an **infinite loop**. Always ensure your loop can reach its stopping condition (unless an intentional infinite loop is required).

### 5. The `do-while` loop
Executes the block **first**, then checks the condition (notice the semicolon after `while (condition);`):

```cpp
#include <iostream>

int main() {
    int number = 10;

    do {
        std::cout << number << '\n';
        number++;
    } while (number <= 5);

    return 0;
}
```

Output:
```text
10
```

| Loop | Check timing | Minimum executions |
|---|---|---|
| `while` | Condition checked first | 0 times |
| `do-while` | Code executes first, condition checked after | 1 time |

### 6. The `for` loop
Combines initialization, condition, and update in one header:

```cpp
#include <iostream>

int main() {
    for (int number = 1; number <= 5; number++) {
        std::cout << number << '\n';
    }

    return 0;
}
```

| Part | Code | Purpose |
|---|---|---|
| Initialization | `int number = 1` | Starting point (runs once) |
| Condition | `number <= 5` | Whether to continue |
| Update | `number++` | Move toward stopping |

Execution order:
1. Initialization runs once.
2. Condition is checked; if true, the loop body runs.
3. Update runs.
4. Condition is checked again; repeat until false.

### 7. When should you use each loop?

| Loop | Best suited for | Example |
|---|---|---|
| `while` | Repetition when iteration count isn't known beforehand | Keep asking for a valid password |
| `do-while` | When the block must run at least once | Show a menu at least once |
| `for` | Known repetition pattern or counter | Print numbers 1 to 100 |

### 8. Practical example: Menu-driven application
See [lesson6_menu_loop.cpp](examples/lesson6_menu_loop.cpp):

```cpp
#include <iostream>

int main() {
    int choice;

    do {
        std::cout << "\n--- Utility Menu ---\n";
        std::cout << "1. Display message\n";
        std::cout << "2. Display balance\n";
        std::cout << "3. Exit\n";

        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cout << "Hello! Welcome.\n";
        } else if (choice == 2) {
            std::cout << "Balance: 5000\n";
        } else if (choice == 3) {
            std::cout << "Exiting application...\n";
        } else {
            std::cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}
```

`do-while` fits naturally because the menu must display at least once before deciding whether to repeat.

### 9. Loop controls: `break` and `continue`
- **`break`:** Exits the entire loop immediately.
- **`continue`:** Skips the rest of the current iteration and moves to the next iteration.

```cpp
for (int i = 1; i <= 10; i++) {
    if (i == 5) {
        break; // stops at 5 -> prints 1, 2, 3, 4
    }
    std::cout << i << '\n';
}
```

```cpp
for (int i = 1; i <= 5; i++) {
    if (i == 3) {
        continue; // skips 3 -> prints 1, 2, 4, 5
    }
    std::cout << i << '\n';
}
```

### 10. Connection to Qt desktop applications
Desktop utilities (such as a system monitor) use loops to check processes, read records from files, display devices, or process selected items—often with range-based `for` loops over Qt containers:

```cpp
for (const QString &name : names) {
    std::cout << name.toStdString() << '\n';
}
```

### 11. Practice exercises
Starter file: [lesson6_loops_practice.cpp](exercises/lesson6_loops_practice.cpp)

1. **Counting:** Print numbers from `1` to `20` using a `for` loop.
2. **Even numbers:** Print even numbers from `2` to `20` using a `while` loop.
3. **Menu:** Create a menu using `do-while` that repeats until the user chooses `0`.

Type, build, run, and experiment by deliberately changing conditions to observe the behavior.

### 12. Lesson recap
- Loops solve repetitive instructions.
- `while` checks before executing; `do-while` executes before checking.
- `for` combines initialization, condition, and update.
- `break` exits the loop; `continue` skips the current iteration.

**Next up:** Lesson 7: Functions (continued in [A3 — Functions, Scope & Pointers](../A3_Functions_Scope_Pointers/reading.md)).

---

## Connect it
Ask yourself:
1. Which C++ or Qt concept does this build on?
2. What real application would need this?
3. When would this approach be unnecessary or risky?
4. Which similar concept could be confused with it?

## Test it
Answer the checkpoint questions without looking at the reading. Do not reveal solutions to yourself until you have attempted all questions.
