# Systems Programming Laboratory - Assembler Project

### 🏆 Final Grade: 100

A dual-pass assembler for a custom 24-bit architecture assembly language, written in ANSI C.
This project was developed as the final assignment (Maman 14) for the Open University of Israel course "20465 - Systems Programming Laboratory".

## 📌 Overview

The program reads assembly source files (`.as`), processes macros, compiles the code into machine language, and exports the output files required for a linker/loader.

### Key Features
* **Macro Expansion:** Pre-processor handling of macro definitions (`mcro` ... `mcroend`).
* **Two-Pass Assembly Process:**
    * **First Pass:** Symbol table generation, syntax validation, and code size estimation.
    * **Second Pass:** Binary encoding, addressing resolution, and entry/external handling.
* **Error Handling:** Comprehensive error reporting including syntax errors, undefined symbols, and addressing violations.

## 🛠️ The Machine Model
The assembler targets a hypothetical 24-bit CPU architecture defined in the course specifications:
* **Memory:** 4096 words (24-bit width).
* **Registers:** 8 general-purpose registers (`r0`-`r7`) + PSW.
* **Instruction Set:** 16 opcodes including `mov`, `cmp`, `add`, `sub`, `lea`, `clr`, `not`, `inc`, `dec`, `jmp`, `bne`, `jsr`, `red`, `prn`, `rts`, `stop`.
* **Output Format:** Machine code is exported in Base64/Hex format.

## 📂 Project Structure

### Source Code
* **Core Logic:**
    * `main.c`: Entry point, orchestrates the assembly process.
    * `preprocessor.c`: Handles macro expansion and generates `.am` files.
    * `second_pass.c`: Completes binary encoding and resolves entry/external labels.
* **Parsing & Validation:**
    * `parser.c`: Lexical analysis and line parsing.
    * `instructions.c`: Analysis of instruction structure and operands.
    * `directives.c`: Handling of data directives (`.data`, `.string`, `.entry`, `.extern`).
    * `labels.c`: Label validity checks and management.
* **Data Structures & Utils:**
    * `symbol_table.c`: Linked list implementation for managing symbols.
    * `writeFiles.c`: Generates the final output files (`.ob`, `.ent`, `.ext`).
* **Build:** `Makefile` for automated compilation.

### Test Files
The repository includes sample inputs to demonstrate the assembler's capabilities:
1.  **`basic_example.as`**: Demonstrates basic instructions, data storage (`.data`, `.string`), and external/entry labels.
2.  **`all_opcodes_test.as`**: A comprehensive test containing all 16 supported opcodes to verify full instruction set support.

## 🚀 Building and Running

### Prerequisites
* GCC Compiler
* Make

### Compilation
To compile the project using the included Makefile:
```bash
make
