# Two-Pass Assembler for a Custom 10-bit Architecture

## Project Overview
A robust **Assembler** developed in **C**, designed to translate assembly language source code into machine code for a simulated processor. The project implements a complete compilation pipeline, including macro expansion, symbol table management, and binary code generation.

## Key Features
- **Macro Pre-processor:** A custom-built pre-processor that handles macro definitions and expansions (`mcro` / `mcroend`), optimizing the source code before the assembly process.
- **Two-Pass Assembly:**
    - *First Pass:* Performs lexical analysis, populates the symbol table, and calculates memory offsets.
    - *Second Pass:* Completes the translation to machine code, resolves labels, and generates final output files.
- **Complex Data Structures:** Supports various data directives including `.data`, `.string`, and specialized `.mat` (matrix) structures.
- **Output Generation:** Produces multiple output formats: Object files (`.ob`), Entry files (`.ent`), and External files (`.ext`).
- **Error Handling:** Features a comprehensive error-reporting system that identifies syntax errors and memory failures with precise line numbers.

## Technical Skills Demonstrated
- **Low-level memory management** in C (`malloc`, `realloc`, `free`).
- **File I/O operations** and string manipulation.
- **Implementation of data structures** (Linked Lists, Symbol Tables).
- **Computer architecture** and assembly processes.