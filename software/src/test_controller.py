import serial
import yaml
from param_variator import set_parameters
from data_logger import log_data, plot_results

class TestController:
    def __init__(self, config_path, port='/dev/ttyUSB0', baudrate=115200):
        with open(config_path, 'r') as f:
            self.config = yaml.safe_load(f)
        self.serial = serial.Serial(port, baudrate, timeout=1)
        self.results = []

    def run_test(self, test_name):
        print(f"Running test: {test_name}")
        self.results = []
        test_params = self.config['tests'][test_name]
        for params in test_params['parameters']:
            set_parameters(self.serial, params)
            measurement = self.read_measurement()
            if measurement:
                self.results.append({**params, **measurement})
        log_data(self.results, f"results/logs/{test_name}_log.csv")
        plot_results(self.results, test_name, 'results/plots')

    def read_measurement(self):
        line = self.serial.readline().decode().strip()
        if line:
            try:
                parts = line.split(", ")
                measurement = {}
                for part in parts:
                    if "RSSI:" in part:
                        measurement["rssi"] = float(part.split(": ")[1].split(" dBm")[0])
                    elif "SNR:" in part:
                        measurement["snr"] = float(part.split(": ")[1].split(" dB")[0])
                    elif "Sent:" in part:
                        measurement["packets_sent"] = int(part.split(": ")[1])
                    elif "Received:" in part:
                        measurement["packets_received"] = int(part.split(": ")[1])
                    elif "BitErrors:" in part:
                        measurement["bit_errors"] = int(part.split(": ")[1])
                return measurement
            except (IndexError, ValueError):
                print("Error parsing measurement")
                return None
        return None

    def close(self):
        self.serial.close()

if __name__ == "__main__":
    controller = TestController("software/config/tests.yaml")
    controller.run_test("rssi_vs_attenuation")
    controller.close()
# import serial
# import yaml
# from param_variator import set_parameters
# from data_logger import log_data, plot_results

# class TestController:
#     def __init__(self, config_path, port='/dev/ttyUSB0', baudrate=115200):
#         with open(config_path, 'r') as f:
#             self.config = yaml.safe_load(f)
#         self.serial = serial.Serial(port, baudrate, timeout=1)
#         self.results = []

#     def run_test(self, test_name):
#         print(f"Running test: {test_name}")
#         test_params = self.config['tests'][test_name]
#         for params in test_params['parameters']:
#             # Set parameters on MCU
#             set_parameters(self.serial, params)
#             # Read measurements
#             measurement = self.read_measurement()
#             if measurement:
#                 self.results.append({**params, **measurement})
#         log_data(self.results, f"results/logs/{test_name}_log.csv")
#         plot_results(self.results, test_name, 'results/plots')

#     def read_measurement(self):
#         line = self.serial.readline().decode().strip()
#         if line:
#             try:
#                 # Expecting format: "RSSI: -XX.XX dBm, SNR: XX.XX dB"
#                 rssi = float(line.split("RSSI: ")[1].split(" dBm")[0])
#                 snr = float(line.split("SNR: ")[1].split(" dB")[0])
#                 return {"rssi": rssi, "snr": snr}
#             except (IndexError, ValueError):
#                 print("Error parsing measurement")
#                 return None
#         return None

#     def close(self):
#         self.serial.close()

# if __name__ == "__main__":
#     controller = TestController("software/config/tests.yaml")
#     controller.run_test("rssi_vs_power")
#     controller.close()