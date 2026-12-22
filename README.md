# Algebraic Expression Calculator

A C++ program that evaluates algebraic expressions containing lowercase variables and basic arithmetic operators. It allows users to check expression syntax, assign integer values to variables, and calculate the final result.

## Features

- Supports four basic arithmetic operations:
  - Addition (`+`)
  - Subtraction (`-`)
  - Multiplication (`*`)
  - Division (`/`)
- Supports nested parentheses.
- Checks whether opening and closing parentheses are correctly arranged.
- Validates the basic syntax of arithmetic expressions.
- Detects invalid operator sequences and missing operands.
- Identifies unique lowercase variables in the expression.
- Allows users to assign integer values to variables.
- Evaluates expressions according to arithmetic operator precedence.
- Detects division by zero and stops the calculation when it occurs.
- Displays the expression with assigned values and shows intermediate calculation steps.
- Uses a stack-based approach for checking parentheses.

## How It Works

The program follows a step-by-step calculation process:

1. **Enter an Expression:** The user enters an algebraic expression containing lowercase variables and arithmetic operators.
2. **Check Parentheses and Syntax:** The program checks the arrangement of parentheses and validates the expression structure.
3. **Assign Variable Values:** The program identifies unique lowercase variables and asks the user to enter an integer value for each one.
4. **Calculate the Expression:** After completing the previous steps, the program evaluates the expression and displays intermediate calculation steps.
5. **Handle Errors:** The program prevents calculations when the expression has invalid syntax or when a division by zero is encountered.

Multiplication and division are processed before addition and subtraction. Parenthesized expressions are evaluated before the remaining operations.

## Example

**Input:**

```text
a+b*(c-d)
```

**Variable Assignments:**

```text
a = 10
b = 2
c = 8
d = 3
```

**Calculation Steps:**

```text
10+2*(8-3)
10+2*5
10+10
20
```

## Error Handling

The program includes basic checks for common expression errors.

**Invalid syntax examples:**

| Expression | Error |
|---|---|
| `a++b` | Consecutive operators |
| `a+` | Missing operand |
| `*a` | Operator at the beginning |
| `()` | Empty parentheses |
| `a(b+c)` | Missing operator |
| `(a+b` | Unmatched parentheses |

**Division by zero:**

If the divisor evaluates to zero, the program stops the calculation and displays an error message instead of performing the division.

For example:

```text
a/b
```

If `b = 0`, the program reports:

```text
Error: Division by zero is not allowed.
```

## User Interface

The program provides three main options:

| Option | Description |
|---|---|
| 1 | Check parentheses and expression syntax |
| 2 | Assign values to variables |
| 3 | Calculate the expression |

The calculation option becomes available after completing both the syntax check and variable assignment steps.

## Input Limitations

- Maximum input length: 249 characters.
- Variables must be lowercase alphabetic characters (`a-z`).
- Variable values must be integers.
- Only the basic arithmetic operators (`+`, `-`, `*`, `/`) are supported.
- Parentheses can be used to group operations, including nested expressions.
- Unary operators (such as `-a`) and numeric constants written directly in the expression are not supported.
- Division follows integer arithmetic in C++.
- The program performs basic syntax validation rather than implementing a complete arithmetic expression parser.

## Compilation and Execution

Compile using a C++ compiler with C++11 support:

```bash
g++ -std=c++11 Algebraic-Expression-Calculator.cpp -o AlgebraicExpressionCalculator
```

Run on Linux or macOS:

```bash
./AlgebraicExpressionCalculator
```

On Windows:

```bash
AlgebraicExpressionCalculator.exe
```

## Concepts Practiced

- Stack Data Structure
- Character and Integer Arrays
- String Manipulation
- Arithmetic Expression Evaluation
- Operator Precedence
- Parentheses Matching
- Syntax Validation
- Division-by-Zero Handling
- Functions and Classes
- Loops and Conditional Statements
- Input and Output Operations

## Author

**Negar Alimohammadian**

[LinkedIn](https://www.linkedin.com/in/negar-alimohammadian-90a4b732b/)
