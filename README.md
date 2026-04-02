# PLD-COMP Compiler

https://github.com/GonzalesAndy/PLD-COMP

This README acts as an user guide for the PLD-COMP compiler project, detailing its features, build instructions, and usage. For information on the team members, please refer to `TEAM.md`.

To access the developper guide, please refer to `DEVELOPER.md`.

## Overview

PLD-COMP is a C-like compiler project written in C++ with ANTLR4.

Compilation pipeline:
1. Parse C-like source code.
2. Run semantic checks.
3. Build intermediate representation (IR).
4. Emit x86-64 assembly.

Main executable: `compiler/ifcc`

## Quick Start

### Prerequisites

- Linux
- `g++` (C++17)
- `gcc`
- `java`
- ANTLR4 jar + C++ runtime installed locally

Set ANTLR paths in `compiler/config.mk`:

```make
ANTLRJAR=/home/$(USER)/antlr4-install/antlr-4.13.2-complete.jar
ANTLRINC=/home/$(USER)/antlr4-install/include/antlr4-runtime/
ANTLRLIB=/home/$(USER)/antlr4-install/lib/libantlr4-runtime.a
```

### How to launch

From repository root:

```bash
cd compiler
make ifcc
./ifcc path/to/file.c > program.s
gcc program.s -o program
./program
```

## Build

Build only:

```bash
cd compiler
make ifcc
```

Clean and rebuild:

```bash
cd compiler
make clean
make ifcc
```

### How to launch tests
From repository root:

```bash
python3 ifcc-test.py testfiles/
```

ifcc-test.py also now prints a table of the failed tests, with details on the failure.
Furthermore, by naming in a file by the same name as a test with `.in` extension, you can provide input to the test program. For example, for a test named `testfiles/1_input.c`, you can create a file named `testfiles/1_input.in` with the desired input for the test.

## Supported Language Features

Current support includes:

- Types: `int`, `char`, `double`, `void`, and pointers
- Variables, declarations, and assignments
- Operators: arithmetic, logical, bitwise, and comparison operators
- Unary operations: `!`, unary `-`, address-of, and dereference
- Compound assignments, `++`, and `--`
- Arrays:
  - Declaration with a fixed size
  - Optional initializer list
  - Indexing
  - element assignment
- Control flow: `if`/`else`, `while`, `do`/`while`, `for`, `switch`/`case`/`default`, `break`, and `continue`
- Functions: declarations and definitions, calls, and `return` statements with an expression
- Built-in calls such as `getchar` and `putchar`
- Global declarations

## Project Structure

- `compiler/` : compiler source code and build files
- `compiler/ifcc.g4` : ANTLR grammar
- `compiler/backend/x86_64/` : x86-64 backend
- `compiler/generated/` : generated parser/visitor files
- `testfiles/` : test corpus (valid, invalid, not-implemented-yet)
- `ifcc-test.py` : helper runner for single-file and bulk tests
- `ifcc-test-output/` : generated test outputs

