# Sleeping Guard - Master

**Enterprise-Grade Password Management Platform**

The Sleeping Guard Master is the desktop application used by security and IT teams to manage corporate credentials. It is part of the Sleeping Guard ecosystem: a corporate security password manager that combines a physical key with a browser extension for secure authentication.

---

## About

This repository contains the Qt-based admin console for creating, editing, and maintaining organization credentials. The app provides a focused UI for credential administration with local persistence and a foundation for gRPC-based backend integration.

## Key Capabilities

- Create, edit, and delete credential records
- Form validation to ensure complete entries
- Local persistence to `credentials.json`
- Modular model/view setup (Qt model + UI)
- Protobuf/gRPC definitions for backend integration

## Tech Stack

- **Language**: C++17
- **UI Framework**: Qt 6/5 Widgets
- **Build System**: CMake
- **RPC**: gRPC + Protocol Buffers
- **Crypto**: OpenSSL

## Getting Started

### Prerequisites

- C++17 compatible compiler (Clang or GCC)
- CMake 3.16+
- Qt 6 or Qt 5 with Widgets module
- Protobuf + gRPC (with `grpc_cpp_plugin`)
- OpenSSL development libraries

### Build & Run

```bash
# from the repository root
cmake -S . -B build
cmake --build build

# run the app (path may vary by platform)
./build/Sleeping-Guard-Password-Manager
```

> On macOS, the binary might be packaged as a .app bundle inside the build output.

## Project Structure

```
SleepingGuard-master/
├── CMakeLists.txt           # Build configuration
├── main.cpp                 # App entry point
├── mainwindow.*             # Main window UI + logic
├── Credentials.*            # Credential model
├── CredentialsListModel.*   # List model for credentials
├── proto/                   # gRPC / Protobuf definitions
├── resources/               # Icons and assets
└── resources.qrc            # Qt resource collection
```

## Related Repositories

- **Frontend (Marketing / Web)**: https://sleeping-guard.netlify.app

---

If you need help building the project on a specific platform, open an issue and include your OS, compiler, Qt version, and build logs.
