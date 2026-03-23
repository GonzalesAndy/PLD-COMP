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

### `ifcc-test.py` helper options

Use this script when you want GCC-like flags or bulk test execution.

- `-S -o file.s input.c` : compile to assembly only
- `-c -o file.o input.c` : compile + assemble to object file
- `-o exe input.c` : compile + assemble + link to executable
- `-v` : verbose output
- `--help` : full CLI help

Examples:

```bash
python3 ifcc-test.py -S -o output.s testfiles/1_return42.c
python3 ifcc-test.py -c -o output.o testfiles/1_return42.c
python3 ifcc-test.py -o myprog testfiles/1_return42.c
python3 ifcc-test.py testfiles
```

## Supported Language Features

Current support includes:

- Types: `int`, `char`, `double`, pointers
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

## Minimal Examples

### Success example (array test)

Use an existing implemented test file:

```bash
./compiler/ifcc testfiles/TestsOK/arrays/1_simple_array.c > /tmp/ok.s
gcc -o /tmp/ok /tmp/ok.s
/tmp/ok
echo $?
```

Expected exit code: `10`.

### Fail example (not implemented yet test set)

Use one file from `testfiles/NotImplementedYet`:

```bash
./compiler/ifcc testfiles/NotImplementedYet/12_double_type.c > /tmp/fail.s
echo $?
```

Expected behavior: non-zero exit status with parser error output.