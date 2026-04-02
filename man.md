Quartz Language: Compiler Design & Specification Reference

This document serves as the architectural blueprint and strict rulebook for Quartz programming. QZ is a strictly typed, memory-safe language that enforces zero-cost abstractions, strict ownership, and immutability by default.

The compiler's semantic analyzer MUST enforce the Three Golden Rules of QZ before any code generation occurs.

1. The Three Golden Rules (Strict Semantic Enforcement)

The compiler must halt and throw a fatal compilation error if any of the following rules are violated. There are no exceptions.

Rule 1: Values MUST be Initialized

Variables cannot be declared without an immediate assignment. Uninitialized memory is strictly forbidden.

Valid: int num = 9;

Invalid: int num; (Compiler Error: Missing initialization)

Rule 2: Strict Ownership (No Renaming, Only Transformation)

A value in memory can have only one owner/identifier. You cannot bind an existing identifier to a new identifier directly (no aliasing or "renaming"). However, you can use the value to transform it into a new value.

Invalid (Renaming/Aliasing): int falseAge = age; (Compiler Error: Value already owned by 'age'. Cannot reassign owner.)

Valid (Transformation): int realAge = 2 * age; (Allowed: The value of 'age' is read and transformed via an expression to compute a new value for 'realAge'.)

Compiler Implementation Note: The AST must track value ownership. Direct variable-to-variable assignment A = B (where B is an existing primitive/struct without a transformation operation) must trigger a Move or an Ownership Error depending on mutability rules.

Rule 3: Functions MUST Never Return Null

The concept of null does not exist in the safe boundaries of QZ. Functions (proc and prot) must guarantee a valid return type across all execution branches.

If a function signature dictates -> int, the compiler must ensure an int is returned.

Pointers/references (if implemented under the hood) must always point to valid memory.

Compiler Implementation Note: The control flow graph (CFG) must verify that every possible terminal node in a function body resolves to a valid, non-null value matching the signature.

2. Type System & Memory Allocation

QZ distinguishes heavily between Stack and Heap allocations, enforcing different rules for primitive arrays vs. dynamic vectors.

2.1. Primitives (Immutable by Default)

By default, all primitive data types are immutable.

str: String primitive

int: Signed integer

uint: Unsigned integer

float: Floating point decimal

bool: Boolean (true / false)

2.2. Mutability (? Modifier)

To make a primitive mutable, the type must be suffixed with ?.

int? age = 100;
age = 180; # Valid mutation


2.3. Data Structures

Fixed Arrays (Stack-Allocated): Size must be declared explicitly.

Syntax: type[size] identifier = { ... };

Example: int[9] arr = {1, 2, 3, 4, 5, 6, 7, 8, 9};

Vectors (Heap-Allocated): Dynamic sizes, mutable by default.

Syntax: Vect<type> identifier = { ... };

Example: Vect<int> scores = {1, 2, 3, 4};

Hash Maps: Key-value pairs.

Syntax: Map<KeyType, ValueType> identifier = { ... };

Access: identifier["Key"]

3. Lexical & Syntactic Constructs

3.1. Program Structure

Imports: Modules are included using import "module_name".

Standard Output: Built-in keyword echo is used for printing to stdout.

3.2. Object-Oriented Semantics (unit)

Classes or structs are defined as units.

Properties are declared directly inside the unit.

Methods are declared using the prot (protocol/protected) keyword.

Return types are indicated with the -> operator. (e.g., -> void).

unit Car {
    str name = "Hayabusa";
    int speed = 200000;
    
    prot printUnit() -> void {
        echo name;
    }
}


3.3. Standalone Functions (proc)

Global or standalone functions use the proc (procedure) keyword.

The entry point of the application is strictly proc main() -> int. Although void function can be used but no alocation or deallocation of the memory would be done.

Functions return values using the ret keyword.

proc main() -> int {
    ret 0;
}


3.4. Lambda Expressions

QZ supports pure logic transformations via lambdas, prefixed with @.

Syntax: @ReturnType Parameter => Expression;

Example: @int x => x + 1;

Compiler Implementation Note: These should be compiled as pure, anonymous functions. They inherently obey the "Transformation" rule.

4. Compiler Pipeline Requirements

Lexical Analysis (Scanner): Tokenize keywords (unit, prot, proc, import, echo, ret, Vect, Map), operators (->, ?, @, =>), and literals.

Syntax Analysis (Parser): Build the AST. Ensure array sizes are literal integers at compile time.

Semantic Analysis (The Enforcer):

Pass 1: Type Checking.

Pass 2: Initialization Checking (Rule 1).

Pass 3: Ownership & Alias Analysis. Reject direct renaming; allow operations/transformations (Rule 2).



Pass 4: Return Analysis. Ensure all paths return a valid, non-null value (Rule 3).

Code Generation: Emit LLVM IR or target C code depending on the backend, converting Vect and Map to underlying heap-managed constructs.