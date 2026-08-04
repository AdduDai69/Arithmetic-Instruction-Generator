# Arithmetic Expression Instruction Set Generator

## Overview

This project is a C++ program that generates machine instruction formats for arithmetic expressions.

The program accepts an arithmetic expression containing operands (`a-z`), operators (`+`, `-`, `*`, `/`), and parentheses (`()`), converts it to postfix notation, and generates instructions in four different instruction formats:

- Three Address Instructions
- Two Address Instructions
- One Address Instructions
- Zero Address Instructions (Stack Machine)

---

## Features

- Supports operands `a-z`
- Supports operators:
  - Addition (+)
  - Subtraction (-)
  - Multiplication (*)
  - Division (/)
- Supports parentheses `()`
- Converts infix expressions to postfix
- Generates:
  - Three Address Code (TAC)
  - Two Address Code
  - One Address Code
  - Zero Address Code

---

## Requirements

- C++ Compiler (GCC/G++)
- Visual Studio Code (optional)
- Windows, Linux, or macOS

---

## Compilation

Using g++:

```bash
g++ main.cpp -o main
```

---

## Running the Program

### Windows

```bash
main.exe
```

### Linux/macOS

```bash
./main
```

---

## Example Input

```
(a+b)*(c-d)
```

---

## Example Output

### Three Address Code

```
T1 = a + b
T2 = c - d
T3 = T1 * T2
```

### Two Address Code

```
MOV T1, a
ADD T1, b
MOV T2, c
SUB T2, d
MOV T3, T1
MUL T3, T2
```

### One Address Code

```
LOAD a
ADD b
STORE T1

LOAD c
SUB d
STORE T2

LOAD T1
MUL T2
STORE T3
```

### Zero Address Code

```
PUSH a
PUSH b
ADD
POP T1

PUSH c
PUSH d
SUB
POP T2

PUSH T1
PUSH T2
MUL
POP T3
```

---

## Algorithm

1. Read the arithmetic expression.
2. Convert the infix expression to postfix using a stack.
3. Generate Three Address Code using temporary variables.
4. Generate:
   - Two Address Instructions
   - One Address Instructions
   - Zero Address Instructions
5. Display all generated instruction formats.

---

## Constraints

- Operands: `a-z`
- Operators: `+`, `-`, `*`, `/`
- Parentheses: `()`
- Valid arithmetic expressions only.

---

## Project Structure

```
Arithmetic-Instruction-Generator/
│
├── main.cpp
└── README.md
```

---

## Author

Developed as a Compiler Design project to demonstrate instruction generation using different instruction formats.
