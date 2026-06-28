# Pick-to-Light Warehouse Logistics System

A dual-node industrial automation system engineered for warehouse inventory optimization. The system establishes a distributed network utilizing two distinct Microchip PIC18F4580 microcontrollers communicating over an industrial CAN Bus (Controller Area Network) to coordinate real-time part picking operations.

---

## 🛠️ System Architecture

The project is structured into two separate, independent firmware subsystems that interact across the CAN interface boundaries:

### 1. Master Sub-System (`/master`)
Acts as the central command hub or inventory gateway coordinator.
*   **`src/bsp/`**: Low-level hardware abstraction layers managing CAN communication (`can.c`), asynchronous console tracking via UART (`uart.c`), and local interface outputs via a Character LCD (`clcd.c`).
*   **`src/services/`**: Centralized system Interrupt Service Routines (`isr.c`) routing hardware events.
*   **`src/core/`**: Primary application execution loop (`main.c`) handling global stock tables and routing item dispatch frames down the network.

### 2. Slave Sub-System (`/slave`)
Represents an individual physical storage bin or picker bay location module.
*   **`src/bsp/`**: Local node hardware interfaces handling CAN frames, localized Seven Segment Displays (`ssd_display.c`), localized character LCDs, internal EEPROM, external interrupts, and tactile feedback via a digital keypad matrix.
*   **`src/services/`**: Localized high-priority ISR loop capturing frame hits and tracking timing tasks.
*   **`src/core/`**: Deep business state engines governing picking states (`main.c`), bin category profiling (`category.c`), pick configuration editing handlers (`edit.c`), value validation safeguards (`check_edit_value.c`), and localized node verification arrays (`check_nid.c`).

---

## 📋 Technical Prerequisites & Environment Layout

### Hardware Infrastructure Targets
*   **Processing Units**: 2x Microchip PIC18F4580 Microcontrollers (1 Master, 1 Slave)
*   **Network Interface**: Integrated CAN Controller Peripherals paired with physical Transceivers (MCP2551 or similar)
*   **Master I/O Interfaces**: 16x2 Character LCD, Serial USB-to-TTL Adapter
*   **Slave I/O Interfaces**: Multiplexed Seven Segment Display (SSD), Character LCD, Digital Matrix Keypad, Internal non-volatile Data EEPROM block

### Software Toolchain Configuration
*   **Compiler Engine**: Microchip XC8 Compiler v1.36 (installed locally at `/opt/microchip/xc8/v1.36/`)
*   **Build Automation**: GNU Make 4.0 or higher

---

## 🚀 Repository Directory Blueprint

```text
Pick_to_light/
├── .github/workflows/
│   └── dual-firmware-ci.yml  # Parallel matrix GitHub Actions CI pipeline
├── master/                   # --- Central Command Node Base ---
│   ├── include/              # Public master headers
│   │   ├── bsp/
│   │   └── core/
│   ├── src/                  # Master logic files
│   │   ├── bsp/
│   │   ├── services/
│   │   └── core/
│   └── Makefile              # Dedicated Master compiler script
├── slave/                    # --- Subordinate Storage Module Base ---
│   ├── include/              # Public slave headers
│   │   ├── bsp/
│   │   └── core/
│   ├── src/                  # Slave logic and evaluation engines
│   │   ├── bsp/
│   │   ├── services/
│   │   └── core/
│   └── Makefile              # Dedicated Slave compiler script
├── .gitignore                # Global project whitelist filter
├── Makefile                  # Root orchestration and deployment script
└── README.md                 # Complete system reference instruction manual
```

---

## ⚙️ Compilation and Automation Management

The workspace relies on a top-level routing script that delegates compilation orders cleanly into both sub-systems without intermediate file pollution in the root layout.

### Build All Target Firmwares
To compile the source trees for both the Master and the Slave modules simultaneously, run this command in your root directory:
```bash
make
```
This builds and packages individual Intel Hex binary files (`pic18F4580.hex`) inside both the `/master` and `/slave` root directories.

### Build Individual Sub-Systems Safely
To isolate code generation tracking to just one microcontroller profile:
```bash
make master    # Compiles only the Central Command Node
make slave     # Compiles only the Remote Location Bin Module
```

### Complete Code Intermediates Purge
To completely clear away object binaries (`.p1`), tracking schemas (`.d`), preprocessor outputs (`.pre`), diagnostic reference arrays (`.map`), and firmware images across the entire workspace tree:
```bash
make clean
```

---

## 🕹️ Operational Walkthrough & Interface Capabilities

### 1. Provisioning Node Verification
*   **Startup Mapping**: Upon starting up, the Master runs initial loops to verify the CAN network status. 
*   **ID Allocation**: The Slave initializes its localized configurations using `check_nid.c`, validating its hardcoded Node ID against the network bus parameters.

### 2. Dispatched Picking Sequence
*   **Master Ordering**: An allocation command or stock request arrives at the Master node (simulated via UART console input or central system trigger). The Master translates this command into a data package and fires it across the differential CAN bus interface using `can.c`.
*   **Slave Recognition**: Every Slave node on the bus receives the frame. The target node validates its matching index via its local ISR. Once matched, it switches out of idle monitoring mode.
*   **Light Guidance Prompt**: The targeted Slave node triggers its Seven Segment Display (`ssd_display.c`) and character LCD to flash the requested item quantity, physically guiding warehouse operators to the correct bin location.

### 3. Fulfilling and Modifying Requests
*   **Quantity Adjustments**: If an operator finds that the bin does not have enough stock, they can use the Slave's local digital keypad (`digital_keypad.c`) to switch to edit mode (`edit.c`). 
*   **Safety Checking**: The system uses `check_edit_value.c` to run instant logic checks, ensuring the edited count matches safety boundaries.
*   **Completion Handshake**: Once the operator picks the required items, they tap the confirmation switch. The Slave records the final transaction parameters into its non-volatile memory block (`eeprom.c`) and transmits a success handshake packet back across the CAN bus to update the central Master node data tables.

