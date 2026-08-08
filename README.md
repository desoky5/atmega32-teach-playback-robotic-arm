# ATmega32 Teach & Playback Robotic Arm

A layered embedded-systems project implementing a **teach-and-playback robotic arm** on the AVR ATmega32, developed as a graduation project by a 4-member team. The arm is manually positioned by the user through hold-to-move controls, waypoints are recorded on demand, and stored sequences can be played back autonomously — with all waypoint data persisted in external EEPROM across power cycles.

---

## Overview

| | |
|---|---|
| **MCU** | ATmega32 |
| **Actuation** | 1× Stepper motor (base rotation) · 3× Servo motors (joints + gripper) |
| **Input** | 4×4 matrix keypad (hold-to-move interaction model) |
| **Display** | 2×16 character LCD (HD44780, parallel interface) |
| **Storage** | External I2C EEPROM (persistent waypoint storage) |
| **Toolchain** | Eclipse + AVR-GCC, simulated in SimulIDE |

### Core functionality
- **Teach mode** — user jogs each joint/servo and the stepper via keypad; positions are saved as waypoints on command.
- **Playback mode** — stored waypoint sequences are replayed automatically, driving the stepper and servos through the recorded motion.
- **Persistent storage** — waypoints survive power loss via external I2C EEPROM, so a taught sequence doesn't need to be re-recorded every session.
- **Status feedback** — current mode, waypoint index, and system state shown on the 2×16 LCD.

---

## System Architecture

The codebase follows a strict layered architecture to keep hardware access isolated from application logic:

```
LIB   → Generic, hardware-independent utilities (STD_TYPES, BIT_MATH, etc.)
MCAL  → Microcontroller Abstraction Layer (direct register access: DIO, Timer, I2C, EXTI, ADC, EEPROM)
HAL   → Hardware Abstraction Layer (device drivers built on MCAL: Servo, Stepper, Keypad, LCD, External EEPROM)
APP   → Application logic (state machine, mode control, waypoint management)
```

Each MCAL/HAL module is split into three files:
- `MODULE_int.h` — public interface (function prototypes, exported types)
- `MODULE_prv.h` — private definitions (register addresses, internal macros)
- `MODULE_prg.c` — implementation

All modules share a common `STD_TYPES.h` (`u8`, `u16`, `u32`, ...) and `BIT_MATH.h` for consistent, portable register manipulation.

---

## Repository Structure

```
atmega32-teach-playback-robotic-arm/
├── LIB/
│   ├── STD_TYPES.h
│   └── BIT_MATH.h
├── MCAL/
│   ├── DIO/
│   ├── TIMER/
│   ├── I2C/
│   ├── EXTI/
│   ├── ADC/
│   └── EEPROM/
├── HAL/
│   ├── SERVO/
│   ├── STEPPER/
│   ├── KEYPAD/
│   ├── LCD/
│   └── EXT_EEPROM/
├── APP/
│   ├── app_int.h
│   └── app_prg.c
├── include/
│   └── arm_interfaces.h     # Shared types & driver function signatures
├── docs/
│   └── eeprom_memory_layout.md
├── .gitignore
└── README.md
```

---

## Shared Interface & Memory Layout

To allow parallel development, the team agreed on a shared `arm_interfaces.h` — defining the `Waypoint_t` struct and clean, stable function signatures (e.g. `EEPROM_SaveWaypoint`, `EEPROM_LoadWaypoint`) — **before** splitting into individual driver work. This let each member build and test against a fixed contract independently.

**EEPROM layout:**
- Byte `0x00` — waypoint count
- 4 bytes per waypoint (one byte per actuator: stepper + 3 servos)
- Up to **~127 waypoints** within 512 bytes of EEPROM

---

## Team & Ownership

| Area | Owner |
|---|---|
| EEPROM / I2C driver + waypoint state machine | Omar Desoky |
| Servo (PWM) + Stepper drivers | Teammate |
| Application-layer UI (keypad handling, LCD flow) | Teammate |
| Application-layer UI (mode control) | Teammate |

All application-layer contributors build strictly on top of the existing HAL/MCAL drivers — no direct register access outside their designated layer.

---

## Building & Simulation

1. Import the project into **Eclipse (CDT + AVR plugin)** or open with your preferred AVR-GCC toolchain.
2. Build target: `ATmega32`, clock: *(fill in F_CPU, e.g. 8 MHz internal / external)*.
3. Flash via **USBasp** or your programmer of choice.
4. For pre-hardware validation, load the project into **SimulIDE** using the provided wiring/schematic (see `docs/` if included).

---

## Branching & Workflow

- `main` — stable, integration-tested code only.
- `feature/<driver-name>` — one branch per driver/module (e.g. `feature/eeprom-driver`, `feature/servo-pwm`).
- Changes are merged via pull request and reviewed against `arm_interfaces.h` before merging into `main`.

---

## Repository Hygiene

This repo tracks only source, headers, and documentation. IDE and build-generated files — `.settings/`, `.cproject`, `.project`, `Debug/`, `Release/` — are intentionally excluded via `.gitignore` and were removed from version control after initial setup using:

```powershell
git rm -r --cached .settings
git rm -r --cached Debug
git rm -r --cached Release
git rm --cached .cproject
git rm --cached .project
```

These files are still generated locally by Eclipse as needed — they're just no longer tracked or pushed. If you pull and notice them missing from the repo listing, that's expected; your local Eclipse project will regenerate them automatically when you build.

---

## Contributors

- **Omar Desoky** — EEPROM/I2C driver, waypoint state machine — [@desoky5](https://github.com/desoky5)
- **Mohamed Barakat** — Servo (PWM) + Stepper drivers
- **Mahmoud Essam** — Application-layer UI (keypad handling, LCD flow)
- **Mina Samer** — Application-layer UI (mode control)

*Graduation project — ITI Embedded Systems with AVR summer Training.*
