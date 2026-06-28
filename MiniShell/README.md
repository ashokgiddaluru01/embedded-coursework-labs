# Minishell

Minishell is a custom UNIX command-line interpreter written in C. This program replicates the core behavior of a standard system shell. It handles reading user input, parsing command arguments, running internal built-in operations, executing external system binaries, and managing child processes.

## Features

* Smart Parsing Loop: Reads user input strings dynamically and tokenizes them into command argument arrays.
* Built-in Command Engine: Features native support for built-in operations like echo, cd, pwd, and exit.
* Path Resolution: Automatically parses and detects if a command is a native internal function or an external binary script.
* Process Execution: Spawns child processes safely using fork and execve system controls.
* Job Tracking: Monitors background processes dynamically using a custom linked list data structure.

## System Prerequisites

Before building the project, your computer needs the following tools:
* GCC Compiler (to compile the C source files)
* GNU Make (to read and execute the Makefile build script)

 (to manage source code versions)

## One-Click Environment Setup

You do not need to install the tools or organize the folders yourself. The project includes a setup script that automatically checks your system, updates your package manager, installs dependencies, and creates the folder structure.

To run the one-click setup script, type this command in your terminal:
```bash
chmod +x setup.sh && ./setup.sh
```

The script automatically performs these tasks:
1. Detects your specific Linux operating system (Debian, Ubuntu, Fedora, or Arch Linux).
2. Upgrades and installs GCC, Make, and Git with root access privileges.
3. Automatically creates the required folders named src and include.
4. Moves all your source files (.c files) into src and your header files (.h files) into include.

## Building and Compiling

Once the setup script finishes organizing your files, you can compile the entire project in one step. Type this command in your root directory:
```bash
make
```

The build system will read your Makefile, create a temporary hidden directory called obj to handle compiler assets, and generate a clean, extensionless executable program named minishell in your root folder.

If you ever want to clear out temporary object files and delete the compiled binary to start fresh, run this cleanup command:
```bash
make clean
```

## Running and Using the Program

To launch your custom command-line interface, execute the compiled program from your terminal:
```bash
./minishell
```

Once the prompt opens, you can interact with it just like a regular Linux terminal.

### 1. Running Internal Built-in Commands
Test the native echo feature by typing:
```bash
echo Hello World
```

### 2. Running External System Commands
Test standard system diagnostics and path-resolved operations by typing:
```bash
ls -la
pwd
```

### 3. Automatic File Parsing
The program automatically reads and loads configuration or test parameters directly from the external_commands.txt file sitting in your root directory at runtime.

