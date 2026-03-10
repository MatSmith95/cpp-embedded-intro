# C/C++ for Embedded Systems — Introduction

A practical introduction to C/C++ focused on embedded/microcontroller development.
Relevant context: MATLAB Embedded Coder generates C code; this repo shows the patterns it uses.

## Structure

| Folder | Topic |
|--------|-------|
| `01_basics/` | Variables, types, functions, arrays |
| `02_pointers/` | Pointers and references — critical for embedded |
| `03_structs_classes/` | Structs (C) and Classes (C++) |
| `04_embedded_patterns/` | Patterns used in real firmware: ISR, state machines, fixed-point |

## Why C/C++ for Embedded Control?

- C is the standard language for microcontrollers (Hercules, STM32, Arduino etc.)
- MATLAB Embedded Coder generates C/C++ — understanding it lets you read and modify generated code
- C++ adds classes and objects — useful for organising controller code (e.g. a `StateSpaceController` class)
- No garbage collector, no runtime — you control every byte of memory

## Build & Run (Desktop)

Requires GCC or Clang:
```bash
gcc 01_basics/main.c -o basics && ./basics
g++ 03_structs_classes/classes.cpp -o classes && ./classes
```
