# Python Automation Suite

## Overview
This directory contains the Python automation suite for controlling the RF test bench, sending test parameters to the MCU, and logging results. It communicates with the STM32/SX1276 setup via serial and generates CSV logs and plots.

## Requirements
- Python 3.8+
- Dependencies: Install via `pip install -r requirements.txt`
- Serial connection to MCU (e.g., `/dev/ttyUSB0` on Linux, `COM3` on Windows)
- Firmware flashed to MCU (see `firmware/README.md`)

## Setup
1. Install dependencies:
   ```bash
   pip install -r requirements.txt
   ```
2. Configure test parameters in `config/tests.yaml`.
3. Connect the MCU via USB-to-serial.

## Running Tests
Run the test controller:
```bash
python src/test_controller.py
```
This executes the `rssi_vs_power` test by default, logging results to `results/logs/rssi_vs_power_log.csv` and saving a plot to `results/plots/rssi_vs_power_plot.png`.

## Configuration
- `config/tests.yaml`: Define test scenarios and parameters (e.g., TX power, frequency).
- Update `port` and `baudrate` in `test_controller.py` if needed.

## Output
- **Logs**: CSV files in `results/logs/` (e.g., `rssi_vs_power_log.csv`).
- **Plots**: PNG files in `results/plots/` (e.g., `rssi_vs_power_plot.png`).