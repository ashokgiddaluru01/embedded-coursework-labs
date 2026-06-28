# Arbitrary Precision Calculator

A robust, enterprise-grade C arithmetic engine designed to perform mathematical operations on integers that exceed standard hardware architecture data limits. Standard data types like 64-bit integer (`long long`) or `double` cap out at specific bit lengths; this application handles arbitrarily large numbers using custom memory arrays.

## Prerequisites & System Requirements

Before compiling and running the application, ensure your environment meets the following baseline dependencies:

### Core Build Dependencies
* **GCC Compiler**: `gcc` (version 9.0 or higher recommended supporting C11 standard)
* **GNU Make**: `make` build automation utility (version 4.0 or higher)

To install these prerequisites on Debian/Ubuntu-based systems, execute:
```bash
sudo apt-get update
sudo apt-get install -y build-essential
```

---

## Project Directory Structure

```text
Arbitary_precision_cal/
├── .github/workflows/c-build.yml  # Automated formal CI/CD compilation pipeline
├── include/                       # Public interface and system definitions
│   └── header.h                   # Global structure specifications and macros
├── src/                           # Low-level engine implementations
│   ├── Arbitary_precision_cal.c   # Core execution module & application runtime
│   ├── addition.c                 # Precision addition algorithms
│   ├── subraction.c               # Precision subtraction algorithms
│   ├── multiplication.c           # Precision multiplication algorithms
│   └── calculate_fun.c            # Arithmetic routing logic and validation helpers
├── .gitignore                     # Git tracking exclusion filters
└── Makefile                       # Modular build automation script
```

---

## Compilation Framework

This project employs a clean build system using a dedicated `Makefile` to prevent object files from cluttering the root source directories.

### Build Executable
To compile the entire codebase with maximum optimizations (`-O2`) and full warning diagnostic flags (`-Wall -Wextra`), run:
```bash
make
```
This compilation creates a hidden `obj/` directory for intermediates and produces a clean binary executable inside a newly provisioned `bin/` directory.

### Reset and Purge
To erase intermediate object files (`.o`) and wipe the binary executable to ensure a clean recompilation state, run:
```bash
make clean
```

---

## Operating Instructions & Usage

### Launching the Application
Execute the compiled binary engine directly from your root project directory:
```bash
./bin/Arbitary_precision_cal
```

### Standard Interface Expectations
The calculator operates via standard input (`stdin`). You supply the inputs sequentially when prompted by the application environment:

1. **Operand 1**: Provide an arbitrarily long whole number string (e.g., a 50-digit number).
2. **Operator**: Provide the targeted symbol character (`+`, `-`, `*`).
3. **Operand 2**: Provide the second arbitrary integer string.

### Comprehensive Operational Examples

#### ➕ Addition Example
```text
Enter Operand 1: 99999999999999999999999999999999999999999999999999
Enter Operator : +
Enter Operand 2: 1
Result         : 100000000000000000000000000000000000000000000000000
```

#### ➖ Subtraction Example
```text
Enter Operand 1: 100000000000000000000000000000000000000000000000000
Enter Operator : -
Enter Operand 2: 2
Result         : 99999999999999999999999999999999999999999999999998
```

#### ✖️ Multiplication Example
```text
Enter Operand 1: 123456789123456789123456789
Enter Operator : *
Enter Operand 2: 9
Result         : 1111111102111111102111111101
```

---

## Error Handling Specifications
The runtime execution layer actively monitors input streams for anomalous constraints:
* **Non-Numeric Characters**: Entering alphabetical or structural characters will trigger an input validation exception.
* **Invalid Operator**: Providing symbols outside `+`, `-`, or `*` gracefully aborts execution to prevent undefined behavior.

