# CHIP-8 Emulator

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus)
![Raylib](https://img.shields.io/badge/Raylib-6.0-000000?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows)
![Build](https://img.shields.io/badge/Build-GNU%20Make-orange?style=for-the-badge)
![Tests](https://img.shields.io/badge/CPU%20Tests-45-blue?style=for-the-badge)

A CHIP-8 emulator implemented from scratch in C++17, featuring a modular CPU core, real-time graphics rendering, keyboard input, audio emulation, configurable execution frequency and an automated build system.

The project explores low-level systems programming, computer architecture, instruction execution, memory management and real-time emulation.


## Contents

- [Features](#features)
- [System architecture](#system-architecture)
- [Installation](#installation)
- [Usage](#usage)
- [Keyboard mapping](#keyboard-mapping)
- [Build system](#build-system)
- [Testing](#testing)
- [Compatibility and limitations](#compatibility-and-limitations)
- [Instruction set](#chip-8-instruction-set)
- [Contributors](#contributors)

---

## Features

- Implementation of 34 classic CHIP-8 instructions.
- Fetch-decode-execute CPU architecture.
- 4 KB of emulated memory.
- 16 general-purpose 8-bit registers.
- 16-level subroutine stack.
- 64 × 32 monochrome framebuffer.
- XOR-based sprite rendering and collision detection.
- Hexadecimal keypad emulation.
- Independent 60 Hz delay and sound timers.
- Configurable CPU frequency from 1 to 1000 Hz.
- Default execution frequency of 700 Hz.
- Real-time graphics and audio using Raylib.
- Runtime performance statistics.
- ROM loading with memory bounds validation.
- Exception handling and defensive resource management.
- 45 CPU unit tests covering instructions and edge cases.
- Incremental compilation and automatic dependency tracking.

---

## System Architecture

```mermaid
flowchart TD
    ROM[CHIP-8 ROM] --> Memory[4 KB Memory]
    Memory --> CPU[CHIP-8 CPU Core]
    Runtime[Emulation Runtime] --> CPU
    Runtime --> Timers[60 Hz Timers]
    CPU <--> Registers[Registers and Stack]
    CPU --> Framebuffer[64 x 32 Framebuffer]
    Framebuffer --> Display[Raylib Display]
    Keyboard[Keyboard Input] --> CPU
    Timers --> Audio[Audio Backend]
    Display --> Screen[Application Window]
    Audio --> Speaker[Sound Output]
```

The emulator is divided into three primary components:

| Component | Responsibility |
|-----------|----------------|
| CPU Core | Instruction execution, registers, memory, stack and framebuffer |
| Display Backend | Graphics rendering, keyboard input and audio playback |
| Runtime | CPU scheduling, timer synchronization and application lifecycle |

This separation allows the CPU core to be tested independently of the graphical backend.

---

## CHIP-8 Specifications

| Component | Specification |
|-----------|---------------|
| Memory | 4096 bytes |
| General-purpose registers | 16 × 8-bit |
| Index register | 16-bit |
| Program counter | 16-bit |
| Stack | 16 levels |
| Display resolution | 64 × 32 pixels |
| Keypad | 16 hexadecimal keys |
| Delay timer | 8-bit, 60 Hz |
| Sound timer | 8-bit, 60 Hz |
| ROM start address | `0x200` |
| Font start address | `0x050` |
| Instruction size | 2 bytes |
| Default CPU frequency | 700 Hz |

---

## CHIP-8 Instruction Set

The classic instruction set contains 35 instructions; this emulator implements 34. `0NNN` is intentionally unsupported. `NNN` denotes a 12-bit address, `NN` an 8-bit immediate, `N` a 4-bit immediate, and `X` and `Y` register indices.

| Opcode | Operation |
| :--- | :--- |
| `00E0` | Clear the framebuffer. |
| `00EE` | Return from a subroutine. |
| `1NNN` | Jump to `NNN`. |
| `2NNN` | Call subroutine at `NNN`. |
| `3XNN` | Skip next instruction if `VX == NN`. |
| `4XNN` | Skip next instruction if `VX != NN`. |
| `5XY0` | Skip next instruction if `VX == VY`. |
| `6XNN` | Set `VX = NN`. |
| `7XNN` | Add `NN` to `VX` without updating `VF`. |
| `8XY0` | Copy `VY` into `VX`. |
| `8XY1` | Set `VX` to `VX OR VY`. |
| `8XY2` | Set `VX` to `VX AND VY`. |
| `8XY3` | Set `VX` to `VX XOR VY`. |
| `8XY4` | Add `VY` to `VX`; set `VF` to 1 on carry, otherwise 0. |
| `8XY5` | Subtract `VY` from `VX`; set `VF` to 1 if no borrow, otherwise 0. |
| `8XY6` | Set `VX = VY >> 1`; store the original least significant bit in `VF`. |
| `8XY7` | Set `VX = VY - VX`; set `VF` to 1 if no borrow, otherwise 0. |
| `8XYE` | Set `VX = VY << 1`; store the original most significant bit in `VF`. |
| `9XY0` | Skip next instruction if `VX != VY`. |
| `ANNN` | Set `I = NNN`. |
| `BNNN` | Jump to `NNN + V0`. |
| `CXNN` | Set `VX` to a random byte AND `NN`. |
| `DXYN` | XOR-draw an 8 × N sprite from memory at `I`, at coordinates `(VX, VY)`; set `VF` on pixel collision. |
| `EX9E` | Skip next instruction if the key indexed by `VX` is pressed. |
| `EXA1` | Skip next instruction if the key indexed by `VX` is not pressed. |
| `FX07` | Copy the delay timer into `VX`. |
| `FX0A` | Wait for a keypress and store the key in `VX`. |
| `FX15` | Set the delay timer to `VX`. |
| `FX18` | Set the sound timer to `VX`. |
| `FX1E` | Add `VX` to `I`. |
| `FX29` | Set `I` to the font sprite address for the hexadecimal digit in `VX`. |
| `FX33` | Store the decimal hundreds, tens and units of `VX` at `I`, `I + 1` and `I + 2`. |
| `FX55` | Store registers `V0` through `VX` in memory starting at `I`; advance `I` by `X + 1`. | 
| `FX65` | Load registers `V0` through `VX` from memory starting at `I`; advance `I` by `X + 1`. |

**Implementation notes:** Shift instructions use `VY` as the source; memory transfers advance `I`; sprites wrap at screen boundaries. These choices are not universal across CHIP-8 interpreters.

---

## Technology Stack

| Technology | Purpose |
|------------|---------|
| C++17 | CPU core and runtime implementation |
| Raylib 6.0 | Graphics, keyboard input and audio |
| GCC / MinGW-w64 | Compilation and linking |
| GNU Make | Automated build system |
| MSYS2 UCRT64 | Windows development environment |
| Git and GitHub | Version control and collaboration |

---

## Project Structure

```text
Chip8_Emulator/
│
├── chip8.h             # CPU state and interface
├── chip8.cpp           # Instruction implementation
├── display.h           # Display backend interface
├── display.cpp         # Graphics, input and audio
├── main.cpp            # Emulation runtime
├── Makefile            # Automated build system
├── README.md           # Project documentation
├── .gitignore          # Git exclusion rules
│
├── tests/
│   └── cpu_test.cpp    # CPU unit tests
│
├── test_rom/           # ROMs used for local testing
│
└── build/              # Generated build artifacts
```

The `build/` directory and compiled executables are generated locally and excluded from version control.

---

## Installation

### Prerequisites

- Windows
- MSYS2 with UCRT64 environment
- GCC / MinGW-w64
- GNU Make
- Raylib
- Git

### 1. Install dependencies

Open the MSYS2 UCRT64 terminal and execute:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
pacman -S --needed mingw-w64-ucrt-x86_64-make
pacman -S --needed mingw-w64-ucrt-x86_64-raylib
```

Ensure that the UCRT64 binary directory is available in your system PATH:

```text
C:\msys64\ucrt64\bin
```

### 2. Clone the repository

Open PowerShell after configuring PATH.

```powershell
git clone https://github.com/TiasPal/Chip8_Emulator.git
cd Chip8_Emulator
```

### 3. Build the emulator

```powershell
mingw32-make
```

The build process generates `chip8.exe` in the project root.

---

## Usage

### Run a ROM

```powershell
.\chip8.exe "path/to/game.ch8"
```

### Run with a custom CPU frequency

```powershell
.\chip8.exe "path/to/game.ch8" 500
```

The CPU frequency must be an integer between 1 and 1000 Hz.

If no frequency is specified, the emulator defaults to 700 Hz.

### Run using Make

```powershell
mingw32-make run ROM="path/to/game.ch8"
```

With a custom CPU frequency:

```powershell
mingw32-make run ROM="path/to/game.ch8" CPU_HZ=500
```

Press `Escape` or close the application window to exit.

### Running on Linux

#### 1. Install dependencies

**Ubuntu / Debian:**
```bash
sudo apt update
sudo apt install build-essential git libraylib-dev
```

**Arch Linux:**
```bash
sudo pacman -S --needed base-devel git raylib
```

**Fedora:**
```bash
sudo dnf install gcc-c++ make git raylib-devel
```

#### 2. Clone and build

```bash
git clone https://github.com/TiasPal/Chip8_Emulator.git
cd Chip8_Emulator
make
```

#### 3. Run the emulator

```bash
# Default CPU frequency (700 Hz)
./chip8 "path/to/game.ch8"

# Custom CPU frequency (1–1000 Hz)
./chip8 "path/to/game.ch8" 500

# Using Make
make run ROM="path/to/game.ch8"
make run ROM="path/to/game.ch8" CPU_HZ=500

# Run unit tests
make test
```

> **Note:** On Linux, use `make` instead of `mingw32-make` for all build commands (e.g., `make clean`, `make rebuild`).




---

## Keyboard Mapping

The original CHIP-8 hexadecimal keypad is mapped to a standard QWERTY keyboard.

```text
CHIP-8 Keypad       Keyboard

 1  2  3  C         1  2  3  4
 4  5  6  D         Q  W  E  R
 7  8  9  E         A  S  D  F
 A  0  B  F         Z  X  C  V
```

Game-specific controls depend on the ROM being executed.

---

## CPU Implementation

The CPU follows the fetch-decode-execute instruction cycle.

### Fetch

Two consecutive bytes are fetched from memory and combined into a 16-bit opcode.

### Decode

Bitwise masking and shifting are used to extract the instruction group, register indices, immediate values and memory addresses.

### Execute

The decoded instruction performs operations on the CPU registers, memory, stack, timers or framebuffer.

Supported instruction categories include:

- Arithmetic and logical operations.
- Register and memory operations.
- Conditional branching.
- Subroutine calls and returns.
- Sprite rendering and collision detection.
- Keyboard input.
- Random number generation.
- Timer operations.
- Binary-coded decimal conversion.

The obsolete `0NNN` native machine-code instruction is intentionally not implemented.

---

## Runtime and Timing

The emulator uses a single-threaded runtime with independent CPU and timer accumulators.

Timing is managed using `std::chrono::steady_clock`.

| Subsystem | Frequency |
|-----------|-----------|
| CPU | 700 Hz by default |
| Delay timer | 60 Hz |
| Sound timer | 60 Hz |
| Rendering | Target 60 FPS |

The CPU execution frequency is independent of the target rendering frame rate.

Delta-time accumulation allows the emulator to execute multiple CPU cycles within a single rendered frame. Large time steps are clamped to limit excessive catch-up execution.

Raylib handles rendering and frame pacing.

Runtime statistics are displayed when the emulator exits:

- Total CPU cycles.
- Total timer ticks.
- Elapsed runtime.
- Average CPU execution frequency.
- Average timer frequency.

---

## Graphics and Audio

### Graphics

The emulator maintains a 64 × 32 monochrome framebuffer.

Sprites are drawn using XOR operations, with collision detection performed when an existing pixel is erased.

The framebuffer is rendered using Raylib with a default pixel scale of 10, producing a 640 × 320 application window.

### Audio

The audio backend generates a 440 Hz square-wave tone.

Sound playback is controlled by the CHIP-8 sound timer:

- Sound timer greater than zero: buzzer active.
- Sound timer equal to zero: buzzer inactive.

The emulator can continue operating without audio if the audio device cannot be initialized.

---

## Build System

The project uses GNU Make to automate compilation, linking and testing.

### Supported commands

| Command | Description |
|---------|-------------|
| `mingw32-make` | Build the emulator |
| `mingw32-make all` | Build the emulator |
| `mingw32-make run` | Build and run the default ROM |
| `mingw32-make test` | Compile and execute CPU unit tests |
| `mingw32-make clean` | Remove generated build artifacts |
| `mingw32-make rebuild` | Perform a clean build |
| `mingw32-make -B` | Force recompilation |
| `mingw32-make -j4` | Enable parallel compilation |

The default run target expects `test_rom/3-corax+.ch8` to exist locally. A different ROM can be supplied using the `ROM` variable.

### Build system features

- Separate compilation and linking.
- Incremental builds using object files.
- Automatic header dependency generation using `-MMD` and `-MP`.
- Shared CPU object files between emulator and test builds.
- Dedicated test, clean and rebuild targets.
- Organized build artifact management.

---

## Testing

The CPU core includes 45 assertion-based unit tests.

| Test category | Number of tests |
|---------------|-----------------|
| CPU initialization | 1 |
| Instruction testing | 34 |
| Edge-case testing | 10 |
| Total | 45 |

Run the complete CPU test suite using:

```powershell
mingw32-make test
```

The tests cover:

- Arithmetic overflow and carry flags.
- Subtraction and borrow flags.
- Register operations.
- Conditional instructions.
- Stack overflow and underflow.
- Nested subroutine calls.
- Memory bounds.
- Sprite wrapping and collision detection.
- Timer decrement and underflow.
- Keyboard bounds.
- Register VF edge cases.

Runtime testing has included logo ROMs, instruction test ROMs, Tetris and a custom audio test ROM. These checks do not establish universal ROM compatibility.

---

## Development Roadmap

- [x] CPU architecture and instruction implementation
- [x] Memory and register management
- [x] CPU unit testing
- [x] Graphics rendering
- [x] Keyboard input
- [x] Runtime scheduling
- [x] Audio emulation
- [x] Automated build system
- [x] Project documentation

---

## Contributors

- **Tias Pal** — CPU architecture, instruction implementation, runtime scheduling, testing and build system.
- **Auritro De** — Raylib integration, graphics rendering, keyboard input and audio backend.

---

## References

- [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [Austin Morlan's Chip-8 Building Guide](https://austinmorlan.com/posts/chip8_emulator/)
- [Timendus CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite)
- [CHIP-8 ROM Collection](https://github.com/kripod/chip8-roms)

---

## Disclaimer

This project was developed for educational purposes to explore computer architecture, emulation and low-level systems programming.

Third-party ROMs remain subject to their respective licenses and distribution permissions.
