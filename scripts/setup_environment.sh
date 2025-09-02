#!/bin/bash

echo "Setting up project environment..."

# Install Python dependencies
pip install -r software/requirements.txt

# Install GCC-ARM toolchain (example for Ubuntu)
if ! command -v arm-none-eabi-gcc &> /dev/null; then
    echo "Installing GCC-ARM toolchain..."
    sudo apt-get update
    sudo apt-get install -y gcc-arm-none-eabi
fi

# Install ST-Link (example for Ubuntu)
if ! command -v st-flash &> /dev/null; then
    echo "Installing ST-Link..."
    sudo apt-get install -y stlink-tools
fi

# Create results directories
mkdir -p results/logs results/plots stretch/ml_predictor

echo "Environment setup complete."