# Sentinel

## Overview

Sentinel is a C++ sensor telemetry and diagnostics system designed to simulate the monitoring of aircraft and spacecraft subsystems. The system will collect, validate, process, and analyze sensor data to monitor system health and identify abnormal operating conditions.

## Project Objectives

- Generate and process simulated sensor telemetry.
- Validate incoming sensor measurements.
- Monitor configurable operating thresholds.
- Detect and classify abnormal operating conditions.
- Calculate sensor statistics.
- Record telemetry and diagnostic events.
- Support future integration with embedded hardware.

## Development Environment

| Component | Technology |
| --- | --- |
| Language | C++ |
| Operating System | Ubuntu 24.04 LTS (WSL2) |
| Compiler | GCC |
| Build System | CMake |
| Build Tool | Ninja |
| Debugger | GDB |
| Editor | Visual Studio Code |
| Version Control | Git and GitHub |
| Scripting | Bash |

## Project Structure

```text
Sentinel/
├── src/              # C++ implementation files
├── include/          # C++ header files
├── tests/            # Automated tests
├── docs/             # Technical documentation
├── build/            # Generated build artifacts (not tracked)
├── .vscode/          # Workspace configuration
├── .gitattributes    # Repository file formatting rules
├── .gitignore        # Git exclusion rules
├── CMakeLists.txt    # Build configuration
└── README.md         # Project documentation
```

## Build and Execution

Run the following commands from the project root.

### Configure

```bash
cmake -S . -B build -G Ninja
```

### Build

```bash
cmake --build build
```

### Run

```bash
./build/Sentinel
```

## Project Status

**Current Phase:** Development foundation established.

### Completed

- [x] Establish project objectives and requirements.
- [x] Configure Linux C++ development environment.
- [x] Initialize Git and GitHub repository.
- [x] Establish project directory structure.
- [x] Configure CMake and Ninja build system.
- [x] Implement application entry point.
- [x] Verify successful compilation and execution.
- [x] Establish repository formatting standards.

### Development Roadmap

- [ ] Implement Bash development CLI.
- [ ] Implement persistent diagnostic logging.
- [ ] Implement sensor data models.
- [ ] Implement simulated telemetry generation.
- [ ] Implement sensor data validation.
- [ ] Implement threshold monitoring and fault detection.
- [ ] Implement telemetry statistics.
- [ ] Implement automated unit and integration tests.
- [ ] Configure GitHub Actions CI pipeline.
- [ ] Introduce concurrent telemetry processing.
- [ ] Integrate ESP32 hardware.
