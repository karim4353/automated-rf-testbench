# Automated RF Test Bench for IoT Radios

## Overview
This project builds an automated test platform to evaluate RF transceivers (e.g., LoRa, BLE, Wi-Fi) using embedded systems and Python scripting. It measures performance metrics like RSSI, SNR, packet loss, and signal quality under various conditions, targeting IoT radio testing.

## RF Goals
- **Evaluate RF Performance**: Measure RSSI, SNR, packet loss, and BER under configurable conditions (e.g., TX power, frequency).
- **Automation**: Use Python to automate test execution and data logging.
- **Scalability**: Support multiple RF modules and optional SDR for signal analysis.
- **Employer Appeal**: Demonstrate RF testing, embedded programming, and automation skills relevant to companies like Ericsson.

## Setup Instructions
1. **Hardware**:
   - MCU: STM32 or ESP32 with LoRa SX1276 module.
   - Optional: HackRF One or RTL-SDR for spectrum analysis.
   - RF shielding box and attenuators recommended.
2. **Software**:
   - Install GCC-ARM toolchain for firmware compilation.
   - Python 3.8+ for automation suite (dependencies in `software/requirements.txt`).
3. **Build Firmware**:
   - Navigate to `firmware/` and run `make` to compile.
   - Flash to MCU using ST-Link or similar.
4. **Run Tests**:
   - See `software/README.md` for automation suite setup (to be implemented in Sprint 2).

## Project Structure
- `docs/`: Documentation, diagrams, and screenshots.
- `firmware/`: MCU firmware in C for RF communication and measurements.
- `software/`: Python automation suite for test control and logging.
- `tests/`: Test scripts for specific RF metrics.
- `results/`: Sample logs and plots.
- `stretch/`: Optional features (web dashboard, OTA, ML).