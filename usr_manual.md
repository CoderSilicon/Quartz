# Quartz (QZ) Language Specification & Reference Manual

This document provides the authoritative specification for the Quartz (QZ) programming language, synthesizing both the core semantic rules and the practical implementation patterns derived from the reference codebase. Quartz is a strictly typed, memory-safe systems programming language that enforces zero-cost abstractions, strict ownership, and immutability by default.


## 1. Core Semantic Rules

The Quartz compiler's semantic analyzer enforces three fundamental rules during the compilation pipeline. Violations of these rules result in a fatal compilation error.

### Rule 1: Definite Initialization
Quartz prohibits uninitialized memory. Variables cannot be declared without an immediate assignment.
* **Compliant:** `int num = 9;`
* **Non-Compliant:** `int num;` *(Triggers error: Missing initialization)*

### Rule 2: Strict Ownership & Value Transformation
To guarantee memory safety and prevent aliasing bugs, a specific value in memory may have only one identifier (owner) at any given time. Direct variable-to-variable assignment without an operation is forbidden. To assign data to a new identifier, the existing value must undergo a transformation.
* **Non-Compliant (Aliasing):** `int falseAge = age;` *(Triggers error: Value already owned by 'age'.)*
* **Compliant (Transformation):** `int realAge = 2 * age;` *(Permitted: Reads 'age' and computes a new value for 'realAge'.)*

### Rule 3: Null-Invariance
Quartz does not possess a null reference or null pointer concept. The compiler's Control Flow Graph (CFG) analysis ensures that all functions return a valid value matching their return signature across all possible execution branches.

---

## 2. Type System and Memory Management

### 2.1 Primitive Types
By default, all primitive data types are immutable.
* `str`: String primitive
* `int`: Signed integer
* `uint`: Unsigned integer
* `float`: Floating-point decimal
* `bool`: Boolean (`true` / `false`)

### 2.2 Mutability Specifier (`?`)
To permit mutation, a variable's type must be explicitly declared with the `?` suffix. Direct mutation is allowed exclusively on variables marked with this specifier.
```quartz
int score = 100; # Immutable by default
# score = 200;  <- Triggers compilation error

int? energy = 100;
energy = 180; # Valid mutation
```

`str` and `String` keywords are the only exceptions where ? operator would not take affect and using it can give compile error.

### 2.3 Data Structures
Quartz strictly delineates between stack-allocated and heap-allocated data structures.
* **Fixed Arrays (Stack-Allocated):** Sized explicitly at compile time. Size definition is mandatory.
    * *Syntax:* `type[size] identifier = { ... };`
    * *Example:* `int[9] arr = {1, 2, 3, 4, 5, 6, 7, 8, 9};`
* **Vectors (Heap-Allocated):** Dynamically sized and mutable by default. They are stored in the heap and can grow to arbitrary sizes.
    * *Syntax:* `Vect<type> identifier = { ... };`
* **Hash Maps:** Key-value stores accessed via direct key lookups.
    * *Syntax:* `Map<KeyType, ValueType> identifier = { "Key" : value };`
    * *Access:* `mapping["key"]`

* **Strings:** There is a clear distinction in str and String as `str` stores value on stack immutable and fixed by default and `String` are dynamically allocated growable string which stores on heap.

---

## 3. Functions and Procedures

Quartz offers several specialized procedure declarations to optimize execution behavior and module visibility.

### 3.1 Standard Procedures (`proc`)
Global or standalone functions are defined with the `proc` keyword.
* The mandatory entry point of a Quartz application is `proc main() -> int`.
* A `void` return type is permissible for procedures where no memory allocation or deallocation occurs.

### 3.2 Unary Procedures (`proc!`)
A specialized procedure type declared with `proc!`. These are optimized specifically for single-argument efficiency.
```quartz
proc! customPrint(str x) -> str {
    ret x;
}
```

### 3.3 Exported Procedures (`exp proc`)
Procedures prepended with `exp` are exported, facilitating visibility and access across modular boundaries.
```quartz
exp proc checkisPkg() -> bool { ... }
```

### 3.4 Pure Functions (Lambdas)
Anonymous logic transformations are supported via lambdas, prefixed by `@`. They evaluate as pure functions adhering to the transformation rule.
* *Syntax:* `@ReturnType Parameter => Expression;`
* *Example:* `@int x => x + 1;`
* *Example:* `@str y => str(x * x);` *(where `str()` is used as a type casting or conversion operator)*

---

## 4. Control Flow and Pattern Matching

### 4.1 Conditionals
Conditional `if` statements in Quartz do not require parentheses around the boolean expression. Quartz also supports a strict identity operator `===` for exact type and value comparison.
```quartz
if std::env() === true {
    ret true;
}
```

### 4.2 Pattern Matching (`match`)
Quartz provides native pattern matching via the `match` block. Arms are resolved using the `=>` operator.
```quartz
match std::isString(temp) {
    true  => ret true,
    false => ret false
}
```

---

## 5. Object-Oriented Semantics (Units)

There are no Object Oriented Programming and Struct definitions. Instead quartz uses a special type known as `unit`. Properties are declared directly in the unit scope, and methods are declared with the `prot` keyword. `prot` behaves like `proc` but they are private and cannot be accessed and can only be delcared in *unit scope*. Methods can directly access the properties defined within their unit. 

A Cryst should immeadietly be created via unit after the declaration or other it will result in compile error.

Units do not support any behaviours of struct or oops albeit the structure may look familiar and also tend to be familiar to structs. But they are not.

```quartz

Unit cryst = unit(); 

```
The identifiers are just for reference and cannot be used in real code.
---

```quartz
unit Car {
    str name = "Hayabusa";
    int speed = 200000;
    int architectecture = 1;
    
    prot printUnit() -> void {
        echo name;
        echo speed;
        echo architectecture;
    }
}
```

---

## 6. Module System and Standard Library

* **Imports:** External modules are resolved using string literals: `inlcude "stdio"`.
* **Namespace Resolution:** Core libraries are accessed through the `std::` namespace (e.g., `std::isString()`, `std::env()`).
* **Standard Output:** The built-in keyword `echo` handles standard output operations.

---

## 7. Compiler Pipeline Requirements

To implement a compliant Quartz compiler, the pipeline must adhere to the following pass sequence:

1. **Lexical Analysis:** Tokenize keywords, literals, and operators (including `unit`, `prot`, `proc`, `proc!`, `exp`, `match`, `===`, `->`, `?`, `@`, `=>`).
2. **Syntax Analysis:** Construct the Abstract Syntax Tree (AST) and verify that array sizes resolve to literal integers at compile time.
3. **Semantic Analysis:**
    * *Pass 1:* Type checking.
    * *Pass 2:* Definite initialization verification (Rule 1).
    * *Pass 3:* Ownership and alias analysis (Rule 2). Direct renaming must trigger a Move or an Ownership Error.
    * *Pass 4:* Control flow return analysis (Rule 3). Ensure all possible terminal nodes resolve to valid values.
4. **Code Generation:** Lower the AST to LLVM IR or target C code, lowering `Vect` and `Map` to the respective heap-managed runtime implementations.

***

Would you like me to write a sample program, such as a Binary Search or a custom Linked List implementation, adhering strictly to these exact rules and syntax patterns?