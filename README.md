# B-Minor Compiler - CEN417 Course Project

A minimal compiler for the B-Minor language, implemented in C using Flex and Bison.

## Requirements
- GCC
- Flex
- Bison
- Make

## Building

To build all components:

    make

To clean and rebuild:

    make clean && make

## Components

### B.1 Scanner
Tokenizes B-Minor source files.

    ./scanner input.b

### B.2 Parser
Parses B-Minor source files and validates grammar.

    ./parser input.b

### B.3 Pretty-Printer
Parses and pretty-prints B-Minor source files.

    ./pretty input.b

### B.4 Type Checker
Performs semantic analysis and type checking.

    ./typecheck input.b

### B.6 Code Generator
Generates x86-64 assembly code from B-Minor source.

    ./codegen input.b

This produces input.b.s assembly file. To compile and run:

    gcc input.b.s runtime.c -o output
    ./output

## Project Structure

| File | Description |
|------|-------------|
| scanner.l | Flex scanner definition |
| parser.y | Bison parser and grammar |
| ast.h | AST node type definitions |
| ast.c | AST node creation and printing |
| pretty.c | Pretty-printer main |
| typechecker.c | Type checker implementation |
| typecheck_main.c | Type checker main |
| codegen.c | x86-64 code generator |
| codegen_main.c | Code generator main |
| scanner_main.c | Scanner main |
| runtime.c | Runtime support functions |
| Makefile | Build system |

## B-Minor Language Features Supported

- Integer, boolean, char, string types
- Arrays with fixed size
- Arithmetic operators: +, -, *, /, %, ^
- Comparison operators: <, <=, >, >=, ==, !=
- Logical operators: &&, ||, !
- Control flow: if, if-else, for
- Functions with parameters and return values
- Print statement
- C-style and C++ style comments
- Strict type checking