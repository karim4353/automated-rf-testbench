# Firmware Setup and Flashing

## Overview
This directory contains the embedded firmware for the STM32 MCU with an SX1276 LoRa module. The firmware initializes the RF module, sends test packets, and measures RSSI/SNR.

## Requirements
- STM32F103C8T6 or compatible MCU.
- SX1276 LoRa module.
- GCC-ARM toolchain (`arm-none-eabi-gcc`).
- ST-Link for flashing.
- STM32Cube HAL library (assumed included).

## Build Instructions
1. Install the GCC-ARM toolchain.
2. Run `make` to compile the firmware.
3. Run `make flash` to upload to the MCU via ST-Link.

## Configuration
Edit `include/config.h` to adjust:
- `TX_INTERVAL_MS`: Packet transmission interval.
- `TX_POWER`: Transmission power in dBm.
- `FREQ_868MHZ`: Operating frequency.

## Notes
- Ensure SPI pins are correctly wired (see `docs/hardware_setup.md`).
- Firmware assumes STM32Cube HAL for low-level drivers.