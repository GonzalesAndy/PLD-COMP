# PLD-COMP Compiler

Clean user documentation for building, launching, and validating the compiler.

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

### Launch in 4 commands

From repository root:

```bash
cd compiler
make ifcc
./ifcc ../testfiles/1_return42.c > out.s
gcc -o out out.s && ./out; echo $?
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

## Usage

### `ifcc` CLI (all options)

`ifcc` itself has a minimal CLI.

Supported invocation:

```bash
./compiler/ifcc path/to/file.c > program.s
```

If called with a wrong number of arguments, it prints:

```text
usage: ifcc path/to/file.c
```

So there are no native `-o`, `-S`, or `-c` flags in `ifcc` directly.

### `ifcc-test.py` changes

ifcc-test now allows to feed the stdin of a program :

if the program is named test1.c then by naming a file in the same folder test1.in the content of the file will be sent to the stdin during this program


## Supported Language Features

Current support includes:

- Types: `int`, `char`, `double`, pointers, arrays
- Variables, declarations, assignments
- Operators: arithmetic, logical, bitwise, comparisons
- Unary operations: `!`, unary `-`, address-of, dereference
- Compound assignments and `++` / `--`
- Arrays:
  - declaration with fixed size
  - optional initializer list
  - indexing
  - element assignment
- Control flow: `if/else`, `while`, `do/while`, `for`, `switch/case/default`, `break`, `continue`
- Functions: declaration/definition, calls, return checks
- Built-ins: `getchar`, `putchar`
- Global declarations

## Project Structure

- `compiler/` : compiler source code and build files
- `compiler/ifcc.g4` : ANTLR grammar
- `compiler/backend/x86_64/` : x86-64 backend
- `compiler/generated/` : generated parser/visitor files
- `testfiles/` : test corpus (valid, invalid, not-implemented-yet)
- `ifcc-test.py` : helper runner for single-file and bulk tests
- `ifcc-test-output/` : generated test outputs
