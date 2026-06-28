# Inverted Index Search Engine

A highly efficient, memory-optimized C engine that parses text data files to generate and query an Inverted Index structure. This project behaves similarly to core pieces of database search engines, mapping standalone words directly to their frequency metrics and file source positions for instantaneous runtime text tracking.

## Core Capabilities & Feature Breakdown

*   **Database Creation (`create.c`)**: Iterates through source data documents, splits strings into isolated word nodes, filters symbols, and builds a centralized index hash table/linked list layer.
*   **Index Display (`display.c`)**: Outputs the complete in-memory database structure in a structured map view for administrative verification.
*   **Search Engine (`search.c`)**: Takes a word query and matches it against index structures, instantly reporting matching documents, frequency values, and line anchors.
*   **State Serialization (`save.c`)**: Flushes the runtime memory index database out into a backup file on your storage disk to allow quick loading next time.
*   **Dynamic Updating (`update.c`)**: Appends fresh document targets to the index structure dynamically without destroying or rewriting historical dataset tracks.

---

## Technical Prerequisites & System Layout

### Dependencies
*   **Operating System**: Linux / macOS / Windows WSL2 shell terminal environment
*   **Compiler Infrastructure**: GCC (GNU Compiler Collection) or Clang supporting C11
*   **Automation Utility**: GNU Make

To verify build readiness on Debian/Ubuntu systems, install build packages:
```bash
sudo apt-get update && sudo apt-get install -y build-essential
```

---

## Compilation & Run Workflow

### 1. Build Binary
Compile all architectural files into an optimized system binary file by running:
```bash
make
```

### 2. Execute Search Shell Interface
Run the generated engine directly from the root project setup directory, passing the text files you want to index as command-line arguments:
```bash
./bin/inverter_search data/f1.txt data/f2.txt
```

### 3. Clear Intermediate Build Intermediates
To sweep out binary generation blocks and start an empty, fresh compilation state:
```bash
make clean
```

---

## 🖥️ Expected System Outputs & Interface Execution

When running the application, the shell terminal maps the runtime index operations using the following structured user interface flows:

### 1. Main Interactive Menu Shell
Upon startup, the program lists the operational menu selection array:
```text
===================================================
        INVERTED INDEX SEARCH ENGINE MENU
===================================================
1. Create / Build Database Index
2. Display Database Index Map
3. Search Keyword Database
4. Save Database Index to Disk
5. Update Database Index with New Files
6. Exit System Engine
Enter your choice: _
```

### 2. Creating the Index Database (Choice 1)
The engine opens the passed text files, validates their stream nodes, and sets up memory blocks:
```text
Enter your choice: 1
Status: Parsing document file [data/f1.txt]... Successful.
Status: Parsing document file [data/f2.txt]... Successful.
SUCCESS: Inverted Index database successfully constructed in memory!
```

### 3. Displaying the Index Database Structure (Choice 2)
The index outputs an organized word-to-file frequency database block directly to your terminal panel:
```text
Enter your choice: 2
[Index]   [Word]         [File Count]    [File Name]    [Word Count]
-------------------------------------------------------------------
[0]       "database"     1 file(s)       data/f1.txt    2 time(s)
[1]       "engine"       2 file(s)       data/f1.txt    1 time(s)
                                         data/f2.txt    3 time(s)
[2]       "inverted"     2 file(s)       data/f1.txt    1 time(s)
                                         data/f2.txt    1 time(s)
[3]       "search"       1 file(s)       data/f2.txt    2 time(s)
-------------------------------------------------------------------
```

### 4. Searching for Keywords (Choice 3)
Entering a target word query triggers an immediate indexed node trace scan:
```text
Enter your choice: 3
Enter word to search: engine

SUCCESS: Keyword "engine" was located in the Database Index:
 -> Found in file: data/f1.txt (Frequency: 1 time)
 -> Found in file: data/f2.txt (Frequency: 3 times)
Total aggregate occurrence count: 4
```

### 5. Serialization & Backup Generation (Choice 4)
Choosing to save flushes the live data arrays straight into a text-based storage block (`txt.txt`):
```text
Enter your choice: 4
Status: Compressing live memory linked-list frames...
SUCCESS: Database structure successfully backup-dumped to disk file [txt.txt]!
```

