# Zyvora Core

A native Windows desktop system dashboard built with C++17 and Qt 6.

## Features (v1.0.0)
- Dark crimson desktop interface
- Live CPU utilization via Windows GetSystemTimes
- RAM usage via GlobalMemoryStatusEx
- System-drive usage via QStorageInfo
- Device name and Windows version
- Windows x64 installer generated with Inno Setup
- GitHub Actions CI build

## Build locally
Requirements: Windows 10/11 x64, Visual Studio 2022 C++ workload, CMake 3.21+, Qt 6.8.3 MSVC 2022 64-bit, Inno Setup 6.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

The CI workflow builds a self-contained Qt deployment folder and packages it as `Zyvora-Core-Setup-x64.exe`.

## Roadmap
Process management, startup management, GPU telemetry, and storage explorer are planned. They are not represented as implemented in this initial release.

## License
Copyright (c) Zyvora. All rights reserved.
