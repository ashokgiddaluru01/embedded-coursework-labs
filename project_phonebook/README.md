# C Phonebook Management System

A robust, data-driven contact index manager written in C. The architecture processes data records in memory using dynamic parameters and serializes entries to persistent CSV storage (`phonebook.csv`). It implements standard contact filtering, dynamic entry edits, and array deletion algorithms.

## Functional Module Specifications

*   **Interface Hub (`main.c`)**: Hosts the primary execution shell loop, routing terminal options to specialized data routines.
*   **Contact Insertion (`add.c`)**: Evaluates fields, allocates workspace elements, and appends fresh profile indices.
*   **Database Reporting (`display.c`)**: Renders structured tabular arrays mapping full storage grids to the console line.
*   **Keyword Engine (`search.c`)**: Runs string search operations to extract matched entities based on Name or Number selectors.
*   **Field Modifier (`edit.c`)**: Alters tracking properties of targeted contact blocks interactively.
*   **Records Eviction (`delete.c`)**: Erases matched contact segments and realigns index tracks seamlessly.
*   **System Shared Utilities (`common.c`)**: Provides dynamic buffer validation, cleaning methods, and data parsing handlers.

---

## Technical Prerequisites

### Minimum Toolchain Profiles
*   **Operating System**: Linux / macOS / Windows WSL2 shell terminal environment
*   **Compiler Framework**: GCC or Clang supporting standard C11 configurations
*   **Automation Framework**: GNU Make

To setup dependencies on standard Ubuntu installations:
```bash
sudo apt-get update && sudo apt-get install -y build-essential
```

---

## Compilation & Run Workflow

### 1. Build Compilation
Compile all code trees and generate a clean system binary package file by executing:
```bash
make
```

### 2. Execute Application Interface
Launch the interactive phonebook manager environment shell directly:
```bash
./bin/phonebook_manager
```

### 3. Clear Intermediate Build Files
To sweep out compiled tracking folders (`obj/`, `bin/`) to restart workspace structures:
```bash
make clean
```

---

## 🖥️ Expected System Outputs & Interface Execution

### 1. Interactive Core Shell Main Menu
```text
===================================================
            PHONEBOOK SYSTEM MAIN MENU
===================================================
1. Add New Contact Card Record
2. Display All Tracked Profiles
3. Search Existing Contact Index
4. Edit Existing Profile Parameters
5. Delete Contact Record Node
6. Exit System Application
Enter your choice: _
```

### 2. Tabular Display Output Summary (Choice 2)
```text
===================================================
            CURRENT PHONEBOOK CONTACTS
===================================================
ID      Full Name            Primary Phone       Email Address
---------------------------------------------------
1       John Doe             9876543210          john@example.com
2       Jane Smith           9123456789          jane@example.com
---------------------------------------------------
SUCCESS: Tabular listing finished. Active count: 2
```

