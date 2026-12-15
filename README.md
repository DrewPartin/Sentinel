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
├── .vscode/
│   └── settings.json
├── build/
├── docs/
├── include/
│   └── Logger.h
├── logs/
│   └── sentinel.log
├── src/
│   ├── Logger.cpp
│   └── main.cpp
├── tests/
├── .clang-format
├── .gitattributes
├── .gitignore
├── CMakeLists.txt
├── dev
└── README.md
```

## Development CLI

Sentinel provides a Bash development CLI to simplify common development
operations.

| Command | Description |
| --- | --- |
| `./dev build` | Configure and compile the application. |
| `./dev run` | Execute the compiled application. |
| `./dev clean` | Remove compiled build artifacts. |
| `./dev rebuild` | Clean and recompile the application. |

The `clean` and `rebuild` commands require an existing CMake
build configuration. Execute `./dev build` first on a fresh clone.

### Optional Alias

To invoke the CLI without the `./` prefix, add the following to
`~/.bash_aliases`:

```bash
alias dev='./dev'
```

Reload the Bash configuration using `source ~/.bashrc`.

Commands can then be executed directly from the project root using
`dev build`, `dev run`, `dev clean`, and `dev rebuild`.

### Syntax Validation

Validate the CLI script without executing its operations:

```bash
bash -n dev
```

## Diagnostic Logging

Sentinel implements a thread-safe diagnostic logging system that records
application events to both a persistent log file and the console.

### Features

- Automatic log directory and file creation.
- Persistent, append-only diagnostic logging.
- ISO 8601 UTC timestamps with millisecond precision.
- Configurable minimum severity level.
- Configurable console output.
- Severity-based console color formatting.
- Mutex-protected logging across concurrent threads.
- Immediate flushing of diagnostic entries.

### Severity Levels

| Level | Console Color | Purpose |
| --- | --- | --- |
| DEBUG | Gray | Detailed diagnostic information |
| INFO | Default | Normal application operations |
| WARNING | Yellow | Abnormal but recoverable conditions |
| ERROR | Red | Operation failures |
| CRITICAL | White on red | Severe system failures |

The default minimum severity level is INFO, with console output enabled.

### Log Format

Each diagnostic entry contains a UTC timestamp, severity level,
component name, and descriptive message.

```text
2026-12-15T04:07:07.701Z [INFO] [System] Sentinel initializing...
```

Diagnostic logs are stored in `logs/sentinel.log` and excluded from
version control.

### Validation

The logging system has been manually validated for severity filtering,
persistent storage, append behavior, console configuration, and
concurrent access.

Concurrent logging was tested using three threads generating 100
events each. All 300 events were recorded without missing or
duplicate event numbers.

Thread synchronization applies to workers sharing the same Logger
instance. Automated testing will be introduced in a future milestone.

## Project Status

**Current Phase:** Application development - sensor data modeling.

### Completed

- [x] Establish project objectives and requirements.
- [x] Configure Linux C++ development environment.
- [x] Initialize Git and GitHub repository.
- [x] Establish project directory structure.
- [x] Configure CMake and Ninja build system.
- [x] Implement application entry point.
- [x] Verify successful compilation and execution.
- [x] Establish repository formatting standards.
- [x] Implement Bash development CLI.
- [x] Establish automated C++ formatting standards.
- [x] Implement persistent diagnostic logging.
- [x] Implement configurable severity filtering and console output.
- [x] Implement thread-safe diagnostic logging.
- [x] Validate diagnostic logging functionality and concurrent access.

### Development Roadmap

- [ ] Implement diagnostic log cleanup command.
- [ ] Implement sensor data models.
- [ ] Implement simulated telemetry generation.
- [ ] Implement sensor data validation.
- [ ] Implement threshold monitoring and fault detection.
- [ ] Implement telemetry statistics.
- [ ] Implement automated unit and integration tests.
- [ ] Configure GitHub Actions CI pipeline.
- [ ] Introduce concurrent telemetry processing.
- [ ] Integrate ESP32 hardware.
- [ ] Develop a standalone diagnostic log viewer.
