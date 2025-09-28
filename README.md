# A Language Semantics Instruction

**A Language** is a statically-typed, C++-like programming language designed for structured programming. It supports variable and function declarations, input/output operations, boolean logic, control flow, and expressions, including an `eh?` literal that evaluates to a random boolean (`true` or `false`) at runtime. The language ensures type safety at compile time, meaning all type errors are caught before the program runs. This guide explains how each language feature works, helping you write correct and effective A Language programs.

## Requirements
To compile and run A Language programs, you need the following tools installed:
- **Bison**: A parser generator used to process the language’s grammar.
- **Flex**: A lexical analyzer generator used to tokenize the input source code.
- **C++ Compiler**: A standard C++ compiler (e.g., `g++`) to compile the generated parser and lexer code.
- **Make**: A build automation tool to run the provided Makefile.

Install these tools on your system (e.g., via a package manager like `apt` on Ubuntu: `sudo apt install bison flex g++ make`). Ensure they are accessible in your system’s PATH before building the compiler.

## Build
Run the code snippet below to build the compiler:
```bash
make
```

## Run
```bash
./ac <fileToBeCompiled> -o <OutFile>
```

## 1. Program Structure
An A Language program is a sequence of global declarations (variables or functions). The program must include a `main` function as the entry point, which can return an `int` or `void`. Without a `main` function, the program won’t compile.

- **Example**:
  ```a_lang
  main : () -> int {
      return 0;
  }
  ```

## 2. Declarations
You can declare variables and functions to store data and define reusable code.

### 2.1 Variable Declarations
Variables hold values of a specific type, declared globally or within functions.

- **Syntax**:
  - `<name> : <type>;` (uninitialized)
  - `<name> : <type> = <expression>;` (initialized)
- **Behavior**:
  - **Name**: Choose a unique identifier (e.g., `x`, `counter`) within the scope (global or function).
  - **Type**: Can be `int`, `bool`, or `immutable` versions of these (see Section 3).
  - **Initialization**:
    - Uninitialized variables have no value and should not be used until assigned (doing so may cause unpredictable results).
    - Initialized variables are set to the value of the expression, which must match the variable’s type.
    - Using `eh?` as an initializer (for `bool` variables) assigns a random `true` or `false` at runtime.
  - **Immutable Variables**: Using `immutable` means the variable cannot be changed after its initial declaration or assignment.
  - **Scope**: Global variables are available everywhere; local variables are only available within their function or block.
- **Example**:
  ```a_lang
  x : int;               # Uninitialized integer
  y : int = 42;          # Initialized to 42
  z : immutable bool = eh?; # Randomly true or false at runtime
  ```

### 2.2 Function Declarations
Functions define reusable code with optional parameters and a return type.

- **Syntax**: `<name> : ( <parameters> ) -> <type> { <statements> }`
- **Behavior**:
  - **Name**: A unique identifier for the function (e.g., `add`).
  - **Parameters**: Zero or more variables (e.g., `x : int`), which are immutable within the function.
  - **Return Type**: `int`, `bool`, or `void`. Non-`void` functions must return a value using `return <expression>;`; `void` functions can use `return;` or end without a return.
  - **Body**: A sequence of statements executed when the function is called.
- **Example**:
  ```a_lang
  add : (x : int, y : int) -> int {
      return x + y;
  }
  ```

## 3. Types
A Language has a simple type system to ensure correctness.

- **Primitive Types**:
  - **`int`**: Whole numbers (e.g., -5, 0, 42). Supports arithmetic operations like addition, subtraction, multiplication, and division.
  - **`bool`**: `true` or `false`. Supports logical operations (`and`, `or`, `not`) and comparisons. The `eh?` literal is a `bool` that randomly evaluates to `true` or `false` at runtime.
  - **`void`**: Used only for function return types when no value is returned.
- **Immutable Types**:
  - **Syntax**: `immutable <type>` (e.g., `immutable int`).
  - **Behavior**: Variables with immutable types cannot be changed after initialization or assignment (e.g., no reassignment or modification).
- **Type Safety**: The compiler checks that all operations use compatible types (e.g., you can’t add a `bool` to an `int`).

## 4. Input/Output Operations
A Language provides simple ways to read from and write to the console.

### 4.1 Output to Console
- **Syntax**: `toconsole <expression>;`
- **Behavior**:
  - Prints the value of `expression` to the console, which can be an `int`, `bool`, or string literal (e.g., `"hello"`).
  - For `int`, prints the number (e.g., `42`).
  - For `bool`, prints `true` or `false`.
  - For string literals, prints the text without quotes.
  - No newline is added automatically.
- **Example**:
  ```a_lang
  toconsole 42;         # Prints: 42
  toconsole true;       # Prints: true
  toconsole "Hello";    # Prints: Hello
  ```

### 4.2 Input from Console
- **Syntax**: `fromconsole <variable>;`
- **Behavior**:
  - Reads a value from the console and stores it in `variable`, which must be a mutable `int` or `bool`.
  - For `int`, expects a valid integer (e.g., `123`); otherwise, causes a runtime error.
  - For `bool`, expects `true` or `false` (case-sensitive); otherwise, causes a runtime error.
- **Example**:
  ```a_lang
  x : int;
  fromconsole x;        # Reads an integer into x
  ```

## 5. Expressions
Expressions compute values used in assignments, function calls, control flow, and I/O.

### 5.1 Arithmetic Expressions
- **Operators**: `+` (addition), `-` (subtraction), `*` (multiplication), `/` (division), unary `-` (negation)
- **Behavior**:
  - Operate on `int` values, producing an `int`.
  - Division by zero causes a runtime error.
  - Example: `5 + 3 * 2` evaluates to `11` (multiplication first, then addition).
- **Precedence**: `*` and `/` have higher priority than `+` and `-`. Operators are left-associative (e.g., `5 - 3 - 1` is `(5 - 3) - 1`).

### 5.2 Boolean Logic
- **Operators**: `and`, `or`, `not`, `<`, `>`, `<=`, `>=`, `==`, `!=`
- **Behavior**:
  - Logical operators (`and`, `or`, `not`) work on `bool` values, producing a `bool`.
    - `a and b`: `true` if both are `true`; `false` otherwise. Stops evaluating if `a` is `false`.
    - `a or b`: `true` if either is `true`; `false` otherwise. Stops evaluating if `a` is `true`.
    - `not a`: `true` if `a` is `false`, and vice versa.
  - Comparison operators (`<`, `>`, `<=`, `>=`, `==`, `!=`) work on `int` values, producing a `bool`.
  - `eh?` is a `bool` literal that randomly evaluates to `true` or `false` at runtime.
- **Precedence**: `not` > comparisons (`<`, `>`, `<=`, `>=`, `==`, `!=`) > `and` > `or`. All are left-associative.
- **Example**:
  ```a_lang
  x : bool = 5 < 10 or eh?;  # true if 5 < 10 (short-circuits) or eh? is true
  y : bool = not true;       # false
  ```

### 5.3 Terms
- **Literals**:
  - Integer literals (e.g., `42`) are `int`.
  - String literals (e.g., `"hello"`) are used only in `toconsole`.
  - `true` and `false` are `bool`.
  - `eh?` is a `bool`, randomly `true` or `false` at runtime.
- **Variables**: Refer to a variable’s current value (must be initialized).
- **Function Calls**: `<variable>([arguments])` calls a function, returning its result (or nothing for `void`).
- **Parenthesized Expressions**: `( <expression> )` evaluates to the inner expression’s value.

## 6. Statements
Statements control the flow of execution and perform actions.

### 6.1 Variable Declaration
- **Syntax**: `<name> : <type> [ = <expression> ];`
- **Behavior**: Declares a variable, optionally initialized. See Section 2.1.

### 6.2 Assignment
- **Syntax**: `<variable> = <expression>;`
- **Behavior**:
  - Assigns the value of `expression` to `variable`, which must be mutable and match the expression’s type.
  - If `expression` is `eh?`, assigns a random `bool` (variable must be `bool`).
- **Example**:
  ```a_lang
  x : bool;
  x = eh?;  # x becomes true or false randomly
  ```

### 6.3 Function Call
- **Syntax**: `<variable>([arguments]);`
- **Behavior**: Calls the function with the given arguments, ignoring any return value.

### 6.4 Post-Increment/Decrement
- **Syntax**: `<variable> ++;` or `<variable> --;`
- **Behavior**:
  - Increments or decrements `variable` (must be mutable `int`) by 1.
- **Example**:
  ```a_lang
  x : int = 5;
  x++;  # x becomes 6
  ```

### 6.5 Console I/O
- **Behavior**: See Section 4.

### 6.6 Maybe Statement
- **Syntax**: `maybe <variable> means <expression1> otherwise <expression2>;`
- **Behavior**:
  - If `variable` (must be `bool`) is `true`, assigns `expression1` to `variable`; otherwise, assigns `expression2`.
  - `variable` must be mutable; `expression1` and `expression2` must match `variable`’s type (`bool`).
  - If `variable` is `eh?`, its random `true`/`false` value determines the branch.
- **Example**:
  ```a_lang
  x : bool = eh?;
  maybe x means true otherwise false;  # x stays true or becomes false
  ```

### 6.7 Return
- **Syntax**: `return <expression>;` or `return;`
- **Behavior**:
  - Ends the function, returning `expression`’s value (must match return type) or nothing (`void` functions).
  - If `expression` is `eh?`, returns a random `bool`.

### 6.8 Control Flow
- **While**:
  - **Syntax**: `while ( <expression> ) { <statements> }`
  - **Behavior**: If `expression` (`bool`) is `true`, executes `statements` and repeats. If `expression` is `eh?`, uses its random value.
- **If/Else**:
  - **Syntax**: `if ( <expression> ) { <statements1> } [else { <statements2> }]`
  - **Behavior**: If `expression` (`bool`) is `true`, executes `statements1`; otherwise, executes `statements2` (if present). If `expression` is `eh?`, uses its random value.
- **Example**:
  ```a_lang
  x : int = 5;
  while (x > 0) {
      toconsole x;
      x--;
  }
  ```

## 7. Scoping and Lifetime
- **Global Scope**: Variables and functions declared at the top level are available everywhere and exist for the entire program.
- **Local Scope**: Variables declared in a function or block are only available there and are destroyed when the function/block ends.
- **Shadowing**: A local variable can reuse a global variable’s name, hiding the global one within its scope.

## 8. Error Handling
- **Syntax Errors**: The compiler reports issues like missing semicolons or incorrect syntax.
- **Semantic Errors**:
  - Type mismatches (e.g., assigning `int` to `bool`, using `eh?` in non-`bool` context).
  - Modifying immutable variables.
  - Missing `return` in non-`void` functions.
  - Using uninitialized variables (unpredictable results).
  - Division by zero or invalid `fromconsole` input (runtime errors).
- **Behavior**: Compilation errors prevent running; runtime errors may terminate the program.

## 9. Example Program
```a_lang
x : int = 10;
print : (n : int) -> void {
    toconsole n;
}
main : () -> int {
    y : bool = eh?;  # Randomly true or false
    if (y) {
        print(x);   # Prints 10
    } else {
        toconsole "Small";  # Prints Small
    }
    return 0;
}
```
- **Behavior**:
  - Declares global `x` initialized to 10.
  - Defines `print` to output an integer.
  - In `main`, `y` is randomly `true` or `false` (via `eh?`).
  - If `y` is `true`, prints `10`; otherwise, prints `Small`.
  - Returns `0` to indicate successful execution.