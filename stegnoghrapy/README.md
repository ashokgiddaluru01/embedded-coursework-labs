# Image Steganography Encryption Engine

A robust, pixel-level C steganography utility capable of concealing confidential text messages securely inside uncompressed 24-bit Bitmap (BMP) raster images. The application utilizes LSB (Least Significant Bit) manipulation methodologies to subvert structural detection, rendering visual updates completely imperceptible to human inspection.

## Architectural Mechanisms & Subsystems

*   **Main Command Terminal (`main.c`)**: Manages the CLI menu interaction routing parameter constraints for execution targets.
*   **LSB Encoding Module (`encode.c`)**: Extracts the 54-byte BMP header, updates tracking values, and replaces the least significant bit of raw pixel RGB bytes with the bits of your secret text message.
*   **Extraction Decoding Module (`decode.c`)**: Parses an encoded stego-image, decodes payload size markers, and reconstructs bit values into raw text ASCII text dumps.
*   **System Interface Mappings (`types.h`)**: Registers byte indexing arrays, parameter layouts, and validation result codes globally.

---

## Technical Prerequisites

### Minimum Dependencies
*   **Operating System**: Linux / macOS / Windows WSL2 shell terminal environment
*   **Compiler Toolchain**: GCC or Clang supporting C11 profiles
*   **Automation Framework**: GNU Make

To setup requirements on standard Ubuntu configurations:
```bash
sudo apt-get update && sudo apt-get install -y build-essential
```

---

## Compilation & Run Workflow

### 1. Build Compilation
Compile all modular structures and generate the runtime machine binary application:
```bash
make
```

### 2. Encode Hiding Operation (`-e`)
To conceal a text message payload inside a pristine target cover image asset container:
```bash
./bin/steg_engine -e data/inputs/beautiful.bmp data/inputs/secret.txt data/outputs/encoded.bmp
```

### 3. Decode Extraction Operation (`-d`)
To parse a stego-container image and reconstruct the embedded confidential text document file:
```bash
./bin/steg_engine -d data/outputs/encoded.bmp data/outputs/decoded_srct.txt
```

### 4. Clear Intermediate Build Files
To sweep away temporary compiled tracking object trees (`obj/`, `bin/`):
```bash
make clean
```

---

## 🖥️ Expected System Outputs & Interface Execution

### 1. File Injection Compilation Output (`-e`)
```text
===================================================
           STEGANOGRAPHY ENGINE: ENCODE MODE
===================================================
Cover Image Source  : data/inputs/beautiful.bmp
Secret Text Payload : data/inputs/secret.txt
Output Target Stego : data/outputs/encoded.bmp
---------------------------------------------------
Status: Verifying 54-byte BMP header markers... Valid BMP24.
Status: Calculating bit volume requirements... Sufficient space.
Status: Injecting byte sizing length tracks... Done.
Status: Commencing LSB manipulation mapping... Completely injected.
SUCCESS: Stego image generated successfully!
```

### 2. Extract Data Operation Output (`-d`)
```text
===================================================
           STEGANOGRAPHY ENGINE: DECODE MODE
===================================================
Input Stego Image   : data/outputs/encoded.bmp
Extracted Output    : data/outputs/decoded_srct.txt
---------------------------------------------------
Status: Locating sizing signature payload tags... Found 148 bytes.
Status: Extracting bit arrays from pixel stream matrices...
Status: Reconstructing data stream blocks to ASCII characters...
SUCCESS: Secret message successfully extracted and saved to destination target!
```

