# Repository Guidelines

## Project Structure & Module Organization

CalcOS is ESP32 DevKit firmware using the Arduino framework. The entry point is `src/CalcOS.cpp`; feature code is grouped in `src/` by responsibility: `ALUOperations`, `Display`, `HUD`, `Input`, `Connectivity`, `Languages`, `OS`, and `RAM`. Keep related declarations and implementations together as `.h`/`.cpp` pairs. Images and diagrams are in `imgs/`, `Diagrams/`, and the repository root; `data/` is reserved for LittleFS files. `drivers/TFT_eSPI/` is a checked-in display driver; its board setup is `User_Setup.h`. PlatformIO settings and dependencies are in `platformio.ini`.

## Build, Test, and Development Commands

Run from the repository root with PlatformIO Core installed:

- `pio run -e esp32dev` builds for the configured ESP32 board.
- `pio run -e esp32dev -t upload` builds and uploads to a connected board.
- `pio device monitor -b 115200` opens the serial monitor.
- `pio test -e esp32dev` invokes PlatformIO's test runner. `test/` currently has only an introductory README, with no project-specific tests.

Before flashing, check `drivers/TFT_eSPI/User_Setup.h` against the hardware. `platformio.ini` has a machine-specific extra library path; adjust or remove it if dependency resolution fails.

## Coding Style & Naming Conventions

Follow the existing Arduino C++ style: four-space indentation, braces on control-flow blocks, and descriptive names. Preserve module naming patterns, including PascalCase functions such as `MountExpression()`. Pair `.h` declarations with `.cpp` implementations. Keep pin changes explicit and localized; avoid unrelated edits to vendored driver code. No formatter or linter is configured.

## Testing Guidelines

Build with `pio run -e esp32dev` after firmware changes. Check hardware-dependent behavior (keypad, display, touch, Wi-Fi, BLE) on the target when practical. Place new automated tests under `test/` using PlatformIO's test layout, and document hardware requirements.

## Commit & Pull Request Guidelines

Recent commits use short, descriptive subjects (for example, `Update README with additional content sections`); follow that task-focused style. Pull requests should describe behavior changes, hardware/configuration used, and build results. Include photos or screenshots for display and interaction changes, and link related issues when applicable.

## Configuration & Generated Files

Keep credentials and machine-specific paths out of source control. `.pio/` contains generated build artifacts; do not commit it. Update `platformio.ini` when board settings or library dependencies change.
