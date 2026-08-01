# AcessCheck

AcessCheck is a small C++ project that demonstrates an embedded access-control workflow. It simulates a device that receives a user ID and token, validates the credentials, and either allows or denies the requested operation.

## Overview

The project focuses on demonstrating core C++ concepts such as:

- basic class design
- enum-based state management
- separation of concerns between access validation and device behavior
- a minimal CMake build setup
- simple automated tests

## How it works

- The AccessControlAPI class verifies whether a supplied user ID and token are valid.
- The EmbeddedDevice class processes an operation request and updates its state.
- The DeviceState enum represents the current device state:
  - Locked
  - Unlocked
  - AccessDenied

This implementation uses an in-memory access list rather than a database or external service.

## Project structure

- [include/AccessControlAPI.h](include/AccessControlAPI.h) - public API for access validation
- [include/EmbeddedDevice.h](include/EmbeddedDevice.h) - device interface for handling requests
- [include/DeviceState.h](include/DeviceState.h) - enum defining the device states
- [include/UserAccess.h](include/UserAccess.h) - simple access record structure
- [src/AccessControlAPI.cpp](src/AccessControlAPI.cpp) - access validation logic
- [src/EmbeddedDevice.cpp](src/EmbeddedDevice.cpp) - request handling and state updates
- [examples/demo.cpp](examples/demo.cpp) - sample program showing the workflow
- [tests/access_control_tests.cpp](tests/access_control_tests.cpp) - basic verification tests

## Requirements

- CMake 3.16 or newer
- A C++17 compiler
- On Windows, Visual Studio Build Tools 2022 with the C++ workload is recommended

## Building the project

### Windows (Visual Studio Developer PowerShell)

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
```

### Linux or macOS

```bash
cmake -S . -B build
cmake --build build
```

## Running the demo

After building, run the sample executable:

### Windows

```powershell
./build/Debug/demo.exe
```

### Linux or macOS

```bash
./build/demo
```

## Running tests

```bash
ctest --test-dir build --output-on-failure
```