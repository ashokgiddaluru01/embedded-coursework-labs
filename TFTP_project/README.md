# Trivial File Transfer Protocol (TFTP) Client-Server System

A robust, multi-binary UDP network socket communication subsystem engineered in C, executing the foundational file transaction mechanics of the RFC 1350 Trivial File Transfer Protocol spec. The application isolates a concurrent backend server daemon listener and a transactional console utility client.

## System Components & Directory Breakdown

*   **TFTP Client Terminal App (`/client`)**: Direct connection terminal framework. Implements interactive requests to execute `RRQ` (Read Request / Download) and `WRQ` (Write Request / Upload) commands over UDP loops.
*   **TFTP Background Daemon Engine (`/server`)**: Concurrent background socket socket infrastructure. Tracks incoming frame headers, processes port assignments, manages flow timing timeouts, and validates block numbers.
*   **Isolated Storage Sandboxes (`/shared_storage`)**: Prevents folder cluttering by segregating local files (`client_files/`) from mock remote server directories (`server_files/`).

---

## Technical Prerequisites & Constraints

### Requirements
*   **Operating System**: Linux / macOS / Windows WSL2 shell terminal environment
*   **Networking Stack**: IPv4 Loopback Local Interface support (UDP layer)
*   **Compiler Stack**: GCC or Clang supporting modern standard C11 configurations
*   **Automation Framework**: GNU Make

To setup requirements on standard Ubuntu installations:
```bash
sudo apt-get update && sudo apt-get install -y build-essential
```

---

## Compilation & Execution Workflow

### 1. Build Both Binaries Simultaneously
Compile the entire dual-project application tree layout straight from your root workspace:
```bash
make
```

### 2. Initialize the Server Daemon
Spin up the socket background engine inside a tracking console panel (binds to default port or custom targets):
```bash
./server/bin/tftp_server
```

### 3. Launch the Client Interface
Open a separate execution terminal and trigger the client runtime, passing the target server IP address destination:
```bash
./client/bin/tftp_client 127.0.0.1
```

### 4. Clear Workspace Intermediate Object Files
To completely flush tracking storage spaces and reset compilation flags:
```bash
make clean
```

---

## 🖥️ Expected System Outputs & Interface Execution

### 1. Client Interactive Transaction Command Interface
```text
\$ ./client/bin/tftp_client 127.0.0.1

===================================================
             TFTP NETWORKING CLIENT SHELL
===================================================
Connected Target: 127.0.0.1 (UDP Layer Initialized)
Commands Available: get <filename> | put <filename> | exit
tftp> _
```

### 2. File Download Output Summary Flow (`get sample.txt`)
```text
tftp> get sample.txt
Status: Transmitting RRQ packet frame (Opcode: 01)... Sent.
Status: Awaiting Block 1... Received 512 bytes. Sending ACK 1...
Status: Awaiting Block 2... Received 142 bytes (End of Stream). Sending ACK 2...
SUCCESS: File transfer complete. Saved 654 bytes to [shared_storage/client_files/sample.txt]
```

