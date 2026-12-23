
# AutoECU Architecture

## 1. Overview

AutoECU is a software-based automotive ECU simulator
developed using Embedded C.

## 2. Modules

### Sensor Module
Collects simulated vehicle sensor readings and
validates input values.

### Diagnostics Module
Identifies abnormal sensor conditions and generates
diagnostic codes.

### ECU Controller
Evaluates diagnostic results and determines
the ECU operating state.

### CAN Module
Implements custom CAN-inspired frame serialization,
validation, encoding and decoding.

### Python Analyzer
Reads generated CSV logs and summarizes sensor
readings and diagnostic events.

## 3. Data Flow

Vehicle Sensors
      |
      v
Sensor Validation
      |
      v
Diagnostic Processing
      |
      v
ECU State Controller
      |
      +------> CAN Communication
      |
      v
CSV Logging
      |
      v
Python Log Analyzer

## 4. Testing

Unity is used for C unit testing.
CTest integrates the test executable with CMake.
GitHub Actions automates build and test execution.

## 5. Project Scope

This is a software simulation.
It does not communicate with physical ECUs
or implement the complete CAN protocol.
