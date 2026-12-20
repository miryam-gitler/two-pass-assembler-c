# Two-Pass Assembler in C

A modular two-pass assembler implemented in ANSI C that translates custom assembly source files (`.as`) into machine code output files (`.ob`, `.ent`, `.ext`), including a pre-assembler macro expansion stage.

## My Contribution
This was an academic team project. I was primarily responsible for the **Pre-Assembler** (`pre_assembler.c` / `.h`) and the **Second Pass** (`second_pass.c` / `.h`), including macro expansion, `.entry`/`.extern` validation, symbol address resolution, and final machine code encoding into `.ob`, `.ent`, and `.ext` files.

## Architecture & Key Modules
- **Pre-Assembler (`pre_assembler.c` / `.h`):** Expands macros and generates `.am` files prior to assembly.
- **First Pass (`firstPass.c`, `firstPassLogic.c`):** Parses instructions and directives, builds the symbol table, and calculates instruction/data counters (IC/DC).
- **Second Pass (`second_pass.c`):** Resolves symbol addresses, handles entry/extern references, and encodes final machine code into `.ob`, `.ent`, and `.ext` files.
- **Utilities & Core (`main.c`, `utils.c`, `globals.h`):** File handling, memory/table helpers, and error reporting.

## Build & Run
Compile using the included `makefile`:
`make`

Run the assembler on one or more `.as` files (without the `.as` extension):
`./assembler file1 file2`

## Sample Inputs & Outputs
The repository includes sample `.as` test files (`file1`–`file4`), generated outputs (`.am`, `.ob`, `.ent`, `.ext`), and execution screenshots demonstrating successful runs and error handling.
