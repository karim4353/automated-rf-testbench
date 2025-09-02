# Hardware Setup Guide

## Components
- **MCU**: STM32F103C8T6 (or ESP32 for Wi-Fi/BLE support).
- **RF Module**: Semtech SX1276 (LoRa, 868/915 MHz).
- **Optional SDR**: HackRF One or RTL-SDR for signal analysis.
- **RF Shielding**: DIY Faraday cage (e.g., metal box lined with RF-absorbing foam).
- **Attenuators**: Variable RF attenuator (0–60 dB) to simulate signal degradation.
- **Power Supply**: 3.3V/5V DC for MCU and RF module.
- **Cables/Connectors**: USB-to-serial for MCU communication, SMA cables for RF.

## Assembly
1. Connect SX1276 to STM32 via SPI:
   - MOSI (PA7), MISO (PA6), SCK (PA5), NSS (PA4).
   - DIO0 (PB0) for interrupts.
2. Power the STM32 and SX1276 via 3.3V rail.
3. Place setup in RF shielding box to minimize external interference.
4. Connect attenuator between TX and RX for controlled signal degradation.
5. Optional: Connect SDR to PC via USB for spectrum analysis.

## Schematics
(To be added: Diagram showing STM32, SX1276, and attenuator connections.)

## Notes
- Ensure proper grounding to avoid noise.
- Use high-quality SMA cables for reliable RF connections.
- Verify MCU clock settings for accurate SPI communication.