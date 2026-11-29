# A2 placement check — C++ foundations

**Purpose:** decide which A2 concepts need teaching. This is diagnostic, not an exam. Answer in your own words; say "not sure" when needed. No penalty for gaps.

## Instructions
- Do not search or run code initially.
- For code questions, predict first.
- Explain your reasoning, not just the option.
- You may answer one question at a time in chat.

## Questions

### 1. Variables and types
What is the practical difference between storing `25` in an `int` and `25.5` in a `double`? Why not use one type for everything?

### 2. Constants
What problem does `const double taxRate = 0.18;` prevent? Is `const` mainly about saving memory, or controlling modification?

### 3. Input and output
In this snippet, what does `std::cin` do and what does `std::cout` do?
```cpp
int age{};
std::cout << "Age? ";
std::cin >> age;
```

### 4. Flow control
Predict the output and explain the path taken:
```cpp
int score = 72;
if (score >= 90) {
    std::cout << "A";
} else if (score >= 60) {
    std::cout << "Pass";
} else {
    std::cout << "Retry";
}
```

### 5. Assignment vs comparison
What is the difference between `=` and `==` in C++? What bug might happen if you confuse them?

### 6. Integer division
What does `7 / 2` produce when both operands are integers? Why?

### 7. Loop reasoning
How many times does this loop execute, and what is the final value of `i` after it finishes?
```cpp
int i = 0;
while (i < 4) {
    ++i;
}
```

### 8. Function understanding
Why might we move repeated code into a function instead of copying it into three places?

### 9. Scope
What happens if a variable is declared inside a pair of braces and you try to use it after the closing brace? Explain why.

### 10. Pointers — first look
In plain language, what information does a pointer variable store? How is that different from storing the actual integer value?

## Scoring guide (for the tutor)
- 8–10 strong explanations: move quickly; teach only gaps and verify by coding.
- 5–7: targeted teaching and short practice.
- 0–4: teach A2 foundations in sequence.
- A correct guess without reasoning is not a pass.
