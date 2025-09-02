# Software Guide

## Overview
The software suite automates RF testing for IoT radios, controlling the STM32/SX1276 setup, running tests, and visualizing results. It includes a Python automation suite, test scripts, a web dashboard, and an ML predictor.

## Components
- **Python Automation Suite** (`software/src/`):
  - `test_controller.py`: Orchestrates tests, communicates with MCU via serial.
  - `param_variator.py`: Sets test parameters (e.g., TX power, attenuation).
  - `data_logger.py`: Logs results to CSV and generates plots.
- **Test Scripts** (`tests/`):
  - Scripts for RSSI, packet loss, power vs. battery, frequency drift, and BER tests.
  - Run via `python tests/<test_name>.py`.
- **Web Dashboard** (`stretch/web_dashboard/`):
  - Flask app (`app.py`) to display test results and plots.
  - Run with `python stretch/web_dashboard/app.py` and access at `http://localhost:5000`.
- **ML Predictor** (`stretch/ml_predictor/`):
  - `predictor_model.py`: Trains a linear regression model to predict optimal TX power.
  - Run `python stretch/ml_predictor/predictor_model.py` to train and test.
- **OTA Commands** (`stretch/ota_commands/`):
  - Firmware support for LoRa-based test commands (see `rf_comm_protocol.c`).

## Setup
1. Install dependencies: `pip install -r software/requirements.txt`.
2. Configure `tests.yaml` for test parameters.
3. Flash firmware to MCU (see `firmware/README.md`).
4. Run tests or dashboard as described above.

## Usage
- **Run Tests**: Execute `python tests/rssi_vs_attenuation.py` (or other test scripts).
- **View Results**: Check `results/logs/` for CSV files and `results/plots/` for PNG plots.
- **Access Dashboard**: Start the Flask app and visit `http://localhost:5000`.
- **Predict Parameters**: Run `python stretch/ml_predictor/predictor_model.py`.

## Notes
- Ensure serial port matches your setup in `test_controller.py`.
- OTA requires a second MCU for receiving commands.
- ML model assumes sufficient test data in `results/logs/`.