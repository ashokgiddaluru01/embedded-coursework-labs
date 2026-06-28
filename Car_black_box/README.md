# Car Black Box (Automotive Telemetry & Logging System)

A professional, three-tier embedded firmware subsystem engineered for the Microchip PIC18F4580 microcontroller. This system serves as an automotive flight data recorder (Black Box), capturing real-time vehicle metrics, enforcing security access control, and logging operational telemetry to non-volatile storage.

---

## 🛠️ System Architecture

The firmware implements a decoupled, high-reliability layered layout:

*   **`src/bsp/` (Board Support Package)**: Hardware peripheral drivers interacting directly with the microcontroller hardware and external chips (I2C, SPI, ADC, Timers, UART, Matrix Keypad, and Character LCD).
*   **`src/services/` (System Middleware)**: Core system engines including Interrupt Service Routines (ISR), security hashing/authentication, and event serialization logic.
*   **`src/core/` (Core Logic)**: High-level automotive state machines, UI menu systems, calibration routines, and the primary system kernel (`main.c`).

---

## 📋 System Requirements & Technical Prerequisites

### Hardware Component Targets
*   **Microcontroller**: Microchip PIC18F4580
*   **Display**: 16x2 Character LCD (CLCD)
*   **Timekeeping**: DS1307 I2C Real-Time Clock (RTC) chip
*   **Storage**: External I2C Serial EEPROM (24C02 or similar)
*   **Inputs**: Analog Potentiometer (simulating vehicle speed) & Matrix Keypad

### Toolchain Dependencies
*   **Compiler**: Microchip XC8 Compiler v1.36 (installed at `/opt/microchip/xc8/v1.36/`)
*   **Utility**: Python 3 runtime environment
*   **Flashing Program**: Tiny Bootloader Linux Script (`tinybldlin.py`) installed at `/usr/share/tinybldlin/`
*   **Hardware Interface**: USB-to-TTL Serial Cable connected to system target at `/dev/ttyUSB0`

---

## 🚀 Reorganized Directory Layout

```text
Car_black_box/
├── .github/workflows/
│   └── embedded-ci.yml    # Continuous Integration automated build file
├── include/               # Public API declarations (.h)
│   ├── bsp/               # Low-level hardware definitions
│   ├── services/          # System service engines
│   └── core/              # Main functional application headers
├── src/                   # Source code implementation (.c)
│   ├── bsp/               # Peripheral interactions (I2C, UART, LCD, RTC)
│   ├── services/          # ISR vectors, security, logging logic
│   └── core/              # State machines, menus, user sub-states
├── nbproject/             # Shared MPLAB X IDE project metadata structures
├── .gitignore             # Catch-all repository tracking rules
├── Makefile               # Custom multi-directory automation compiler script
└── README.md              # Software deployment and reference guide
```

---

## ⚙️ Compilation & Deployment Commands

The custom `Makefile` automatically scans all subdirectories, resolves header maps, and generates the hardware flash images without polluting your root folder.

### 1. Build Codebase
To compile all modules and link them into an Intel Hex file, run:
```bash
make
```
This builds and automatically packages intermediate `.p1` files directly within their respective `src/` subdirectories.

### 2. Flash to Target Hardware
Ensure your serial adapter is connected to `/dev/ttyUSB0`, then compile and burn the firmware image to the chip using the bootloader:
```bash
make burn
```

### 3. Clear Intermediate Code Objects
To sweep away all object binaries, dependency tables, preprocessor leftovers, and target map sheets:
```bash
make clean
```

### 4. Create Source Code Backup
To compress only your source directories, includes, and development settings into an archived file:
```bash
make package
```

---

## 💻 System Capabilities & Subsystem Map

*   **Telemetry Processing (`adc.c`, `ds1307.c`)**: Constantly captures incoming voltage shifts to compute real-time velocity while pairing data packets with high-precision timestamps.
*   **Visual Interface (`clcd.c`, `dashboard.c`, `menu.c`)**: Drives a secure screen environment. Shows an active operational dashboard that transitions smoothly into a configuration menu when authenticated.
*   **Secure Authentication Engine (`password.c`, `change_password.c`)**: Implements password blocking, access management, and interactive validation prompts to safeguard dashboard state alterations.
*   **Logging Engine (`store_event.c`, `external_eeprom.c`)**: Serializes speed variations and engine status into compact byte structures, securely pushing records to external non-volatile blocks.
*   **Data Export Pipeline (`uart.c`, `download_log.c`)**: Serializes log buffers out across RS-232 boundaries, enabling terminal software on host computers to capture and read logged data.

