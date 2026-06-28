# Lexical Analyser

A modular, highly optimized C-based compiler front-end parser designed to execute lexical syntax scans on plain text source files. The scanner processes incoming source data streams, segments sequences into structural token substrings, and outputs a complete token table mapping classifications.

## Token Classifications & Core Modules

*   **Compiler Interface Shell (`main.c`)**: Serves as the primary operational terminal loop, pulling source parameters and printing structured token results.
*   **Numeric Validation Subsystem (`numOrVar.c`)**: Evaluates token frames to classify string constants as pure numeric constants (Integers/Floats) or variable tags.
*   **Keyword Detection (`varOrKey.c`)**: Scans string characters against target languages to verify custom identifiers vs. reserved keywords (e.g., `int`, `for`, `if`).
*   **Special Operators Scanner (`special_chars.c`)**: Isolates operational math symbols (`+`, `=`, `*`), braces (`{`, `}`), and punctuation markers dynamically.
*   **String Formatting System (`sfs.c`)**: Manages character strings and text literals to clean string tokens for analysis.

---

## Technical Prerequisites

### Minimum Requirements
*   **Operating System**: Linux / macOS / Windows WSL2 shell terminal environment
*   **Compiler Infrastructure**: GCC or Clang supporting C11 standard profiles
*   **Automation Framework**: GNU Make

To initialize dependencies on Ubuntu-based setups:
```bash
sudo apt-get update && sudo apt-get install -y build-essential
```

---

## Operational Guide & Compilation

### 1. Build Compilation
To parse module code paths and generate a clean system binary, run:
```bash
make
```

### 2. Execute Lexical Analysis
Run the compiled lexer engine directly from the root layout, pointing it at a target testing file (like `test.c`):
```bash
./bin/lexical_analyser test.c
```

### 3. Clear Intermediate Build Files
To wipe out temporary compiled object trees and reset the folder setup:
```bash
make clean
```

---

## 🖥️ Expected System Outputs & Interface Execution

When parsing an input file like `test.c`, the compiler terminal prints the scanned token arrays sequentially using the following structured formatting layout:

```text
===================================================
              LEXICAL ANALYSER OUTPUT
===================================================
Line No.      Token String        Classification
---------------------------------------------------
1             int                 KEYWORD
1             count               IDENTIFIER
1             =                   OPERATOR
1             10                  NUMERIC_CONSTANT
1             ;                   SPECIAL_CHARACTER
2             if                  KEYWORD
2             (                   SPECIAL_CHARACTER
2             count               IDENTIFIER
2             >                   OPERATOR
---------------------------------------------------
SUCCESS: Lexical evaluation finished. Total Tokens Parsed: 9
```

