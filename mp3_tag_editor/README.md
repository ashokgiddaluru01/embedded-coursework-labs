# MP3 Tag Editor (ID3v2 Metadata Engine)

A robust, lightweight command-line tool written in C++ designed to parse, extract, and modify ID3v2 metadata frames embedded inside MP3 audio files. The engine processes internal header fields, handles byte synchronization, and updates track information like Song Title, Artist, Album, and Year directly within the file wrapper.

## Prerequisites

*   **Operating System**: Linux / macOS / Windows WSL2 shell terminal environment
*   **Compiler Infrastructure**: G++ (GNU C++ Compiler) supporting C++17 or newer
*   **Automation Framework**: GNU Make

To install dependencies on Debian/Ubuntu systems:
```bash
sudo apt-get update && sudo apt-get install -y build-essential
```

---

## Compilation & Run Workflow

### 1. Build Binary
Compile your source file into an optimized application binary by running:
```bash
make
```

### 2. View Metadata Layout
Run the generated engine passing the `-v` flag and the path to an MP3 file to parse and inspect its metadata fields:
```bash
./bin/mp3_tag_editor -v samples/audio.mp3
```

### 3. Edit Metadata Values
Modify an MP3 metadata frame by targeting specific identifier flags (e.g., `-t` for Title, `-a` for Artist):
```bash
./bin/mp3_tag_editor -e -t "New Track Title" samples/audio.mp3
./bin/mp3_tag_editor -e -a "Artist Name" samples/audio.mp3
```

### 4. Clear Intermediate Build Files
To sweep out compiled objects and binary locations to reset the repository:
```bash
make clean
```

---

## 🖥️ Expected System Outputs & Interface Execution

### 1. Metadata Viewing Layout Output (`-v`)
When viewing an audio track, the terminal reads metadata blocks and prints them sequentially:
```text
===================================================
             MP3 TAG EDITOR: VIEW MODE
===================================================
File Target : samples/audio.mp3
ID3 Version : ID3v2.3
---------------------------------------------------
SONG TITLE   : Free Your Mind
ARTIST NAME  : En Vogue
ALBUM NAME   : Funky Divas
RELEASE YEAR : 1992
---------------------------------------------------
SUCCESS: Metadata parsing complete.
```

### 2. Tag Editing Operation Output (`-e`)
When altering parameters inside the audio file container:
```text
===================================================
             MP3 TAG EDITOR: EDIT MODE
===================================================
Status: Scanning frame boundary tags... Found TIT2.
Status: Overwriting text data bytes...
Status: Synchronizing file sizing offset indexes...
SUCCESS: MP3 track title updated successfully.
```

