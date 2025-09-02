import serial
import time

def set_parameters(serial_port, params):
    """Send parameters to MCU via serial."""
    tx_power = params.get('tx_power', 14)
    freq = params.get('frequency', 868000000)
    cmd = f"SET_TX_POWER:{tx_power}\nSET_FREQ:{freq}\n"
    serial_port.write(cmd.encode())
    time.sleep(0.1)  # Wait for MCU to process
    print(f"Set parameters: TX Power={tx_power} dBm, Frequency={freq} Hz")