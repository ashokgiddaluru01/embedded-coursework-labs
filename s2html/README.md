# Source-to-HTML Syntax Highlighter Converter (s2html)

A modular C-based lexical processing engine designed to parse raw C source code text files and transform them into syntax-highlighted HTML documents. The engine scans character streams, isolates valid tokens (keywords, literals, strings, preprocessor lines, and comments), and wraps elements in HTML tags mapped to an external CSS stylesheet (`styles.css`).

## Core Subsystems & Feature Breakdown

*   **Main Application Driver (`s2html_main.c`)**: Manages parameter validation flags, initiates file IO streams, and drives parsing loop hooks.
*   **Lexical Event Parser (`s2html_event.c`)**: Tracks stream transitions using structural state matrices to categorize variables, numbers, strings, and operators.
*   **HTML Converter Documenter (`s2html_conv.c`)**: Outputs HTML block templates, translates structural characters (like `<`, `>`, `&`) to safe HTML entities, and embeds formatting inline code tags.
*   **Interface Blueprints (`s2html_conv.h` / `s2html_event.h`)**: Defines macro registers, tracking state flags, and structural event mapping properties.

---

## Technical Prerequisites

### Minimum Toolchain Profiles
*   **Operating System**: Linux / macOS / Windows WSL2 shell terminal environment
*   **Compiler Framework**: GCC or Clang supporting standard C11 configurations
*   **Automation Utility**: GNU Make

To setup dependencies on standard Ubuntu installations:
```bash
sudo apt-get update && sudo apt-get install -y build-essential
```

---

## Compilation & Run Workflow

### 1. Build Compilation
Compile all modular code streams and generate a clean system binary package file by executing:
```bash
make
```

### 2. Run Syntax Highlighter Conversion
Launch the engine passing the targeted input C file path and destination output HTML file path:
```bash
./bin/s2html tests/test.c outputs/test.html
```
*Note: Ensure `styles.css` sits inside the same destination folder as your generated HTML page for browser styles to load correctly.*

### 3. Clear Intermediate Build Files
To sweep out compiled tracking folders (`obj/`, `bin/`) to restart workspace structures:
```bash
make clean
```

---

## 🖥️ Expected System Outputs & Interface Execution

### 1. Terminal Conversion Reporting Log
```text
\$ ./bin/s2html tests/test.c outputs/test.html

===================================================
        SOURCE-TO-HTML CONVERTER ENGINE
===================================================
Input Source Stream  : tests/test.c
Output Target Stream : outputs/test.html
---------------------------------------------------
Status: Parsing global file structure blocks...
Status: Tracking state machine event nodes...
Status: Resolving HTML special entity conversions...
SUCCESS: Parsing complete. HTML document generated successfully!
```

### 2. Under the Hood HTML Generation Output Preview
Your input tokens are rewritten dynamically inside the document wrapper into clean blocks like this:
```html
<!-- Abstract preview snippet of output files -->
<span class="preprocessor">#include &lt;stdio.h&gt;</span>
<span class="keyword">int</span> <span class="function">main</span>() {
    <span class="comment">/* Print verification text block */</span>
    printf(<span class="string">"Syntax Highlight Complete\n"</span>);
    <span class="keyword">return</span> <span class="number">0</span>;
}
```

