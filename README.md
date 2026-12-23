# AutoECU – Automotive Embedded Control & Diagnostics Simulator

A software-based automotive embedded system simulator developed using **Embedded C**, demonstrating sensor monitoring, ECU diagnostics, state management, CAN-style message serialization, and automated unit testing.

## Overview

AutoECU simulates the basic functionality of an automotive Electronic Control Unit (ECU). It monitors vehicle sensor readings, identifies abnormal conditions, generates diagnostic codes, and determines the overall ECU operating state.

The project also includes a Python-based diagnostic log analyzer and a GitHub Actions CI pipeline.

## Key Features

- **Vehicle Sensor Simulation:** Monitors engine temperature, vehicle speed, battery voltage, and fuel level.
- **Sensor Validation:** Validates sensor readings using boundary checks.
- **Fault Diagnostics:** Detects engine overheating, overspeed, low battery, low fuel, and invalid sensor readings.
- **ECU State Machine:** Determines NORMAL, WARNING, and FAULT operating states.
- **CAN Communication Simulation:** Implements standard 11-bit identifier validation and custom frame encoding/decoding with an 8-byte maximum payload.
- **Unit Testing:** Uses the Unity C testing framework.
- **Python Log Analyzer:** Processes generated CSV logs and summarizes diagnostic events.
- **Continuous Integration:** Uses GitHub Actions to automate compilation and unit test execution.

## Technology Stack

| Technology | Purpose |
|---|---|
| Embedded C / C11 | ECU logic and simulation |
| CMake | Build configuration |
| GCC / MinGW | C compilation |
| Unity | Unit testing |
| Python | Diagnostic log analysis |
| Git & GitHub | Version control |
| GitHub Actions | CI automation |

## System Architecture

```text
       Vehicle Sensor Inputs
                |
                v
        Sensor Monitoring
                |
                v
         Sensor Validation
                |
                v
       Diagnostic Processing
                |
                v
          ECU Controller
                |
          +-----+-----+
          |           |
          v           v
      ECU State    CAN Frame
      Management   Simulation
          |           |
          +-----+-----+
                |
                v
          ECU CSV Logs
                |
                v
       Python Log Analyzer
                |
                v
        Diagnostic Summary
```

## Project Structure

```text
AutoECU/
├── include/
│   ├── sensor.h
│   ├── diagnostics.h
│   ├── ecu_controller.h
│   └── can_bus.h
│
├── src/
│   ├── main.c
│   ├── sensor.c
│   ├── diagnostics.c
│   ├── ecu_controller.c
│   └── can_bus.c
│
├── tests/
│   ├── test_main.c
│   ├── unity.c
│   ├── unity.h
│   └── unity_internals.h
│
├── tools/
│   └── log_analyzer.py
│
├── docs/
├── .github/
│   └── workflows/
│       └── ci.yml
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Getting Started

### Prerequisites

- GCC compiler (MinGW on Windows)
- CMake 3.20+
- Python 3
- Git

### Build the Project

```bash
git clone https://github.com/swastik2605/AutoECU.git
cd AutoECU

cmake -S . -B build
cmake --build build
```

### Run AutoECU

Windows:

```powershell
.\build\autoecu.exe
```

Linux:

```bash
./build/autoecu
```

### Run Unit Tests

Windows:

```powershell
.\build\autoecu_tests.exe
```

Linux:

```bash
./build/autoecu_tests
```

### Run Python Log Analyzer

First run the AutoECU executable to generate `ecu_log.csv`.

Then execute:

```bash
python tools/log_analyzer.py
```

## Testing

The project currently includes six unit tests covering:

- Valid engine temperature.
- Invalid engine temperature.
- Low fuel warning.
- Engine overheating fault.
- Valid CAN frame.
- Invalid CAN identifier.

## Continuous Integration

GitHub Actions automatically configures, builds, and runs the unit test executable when code is pushed to the main branch or a pull request is created.

## Future Enhancements

- Real CAN protocol frame implementation and hardware integration.
- Microcontroller integration using STM32.
- AUTOSAR architecture concepts.
- CAN message simulation between multiple ECU nodes.
- Extended diagnostic trouble code management.
- Hardware-in-the-loop testing.

## Project Scope

AutoECU is a software-only educational simulator. Its CAN module currently uses custom frame serialization inspired by CAN concepts; it does not implement the complete physical or data-link layer of the CAN protocol. Diagnostic thresholds are illustrative and are not intended for real vehicle control.

## Author

**Swastik**

Computer Science Engineering | Embedded Software & Automotive Systems

