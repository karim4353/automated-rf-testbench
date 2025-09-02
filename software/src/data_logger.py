import csv
import os
import matplotlib.pyplot as plt

def log_data(results, output_path):
    os.makedirs(os.path.dirname(output_path), exist_ok=True)
    with open(output_path, 'w', newline='') as f:
        fieldnames = ['tx_power', 'frequency', 'attenuation', 'interference_level', 
                      'duration', 'packet_count', 'rssi', 'snr', 'packets_sent', 
                      'packets_received', 'bit_errors']
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        for result in results:
            writer.writerow({k: result.get(k, '') for k in fieldnames})
    print(f"Results logged to {output_path}")

def plot_results(results, test_name, output_dir):
    os.makedirs(output_dir, exist_ok=True)
    plt.figure()
    
    if test_name == "rssi_vs_attenuation":
        x = [r['attenuation'] for r in results]
        y = [r['rssi'] for r in results]
        plt.plot(x, y, marker='o')
        plt.xlabel('Attenuation (dB)')
        plt.ylabel('RSSI (dBm)')
    elif test_name == "packet_loss_vs_interference":
        x = [r['interference_level'] for r in results]
        y = [1 - r['packets_received'] / r['packets_sent'] if r['packets_sent'] > 0 else 0 for r in results]
        plt.plot(x, y, marker='o')
        plt.xlabel('Interference Level')
        plt.ylabel('Packet Loss Rate')
    elif test_name == "power_vs_battery":
        x = [r['tx_power'] for r in results]
        y = [r['rssi'] for r in results]  # Placeholder: battery usage not measured
        plt.plot(x, y, marker='o')
        plt.xlabel('TX Power (dBm)')
        plt.ylabel('RSSI (dBm)')
    elif test_name == "frequency_drift":
        x = [r['duration'] for r in results]
        y = [r.get('freq_drift', 0) for r in results]
        plt.plot(x, y, marker='o')
        plt.xlabel('Duration (s)')
        plt.ylabel('Frequency Drift (Hz)')
    elif test_name == "ber_testing":
        x = [r['packet_count'] for r in results]
        y = [r['bit_errors'] / (r['packets_sent'] * 4) if r['packets_sent'] > 0 else 0 for r in results]
        plt.plot(x, y, marker='o')
        plt.xlabel('Packet Count')
        plt.ylabel('Bit Error Rate')

    plt.title(f'{test_name} Results')
    plt.grid(True)
    output_path = f"{output_dir}/{test_name}_plot.png"
    plt.savefig(output_path)
    plt.close()
    print(f"Plot saved to {output_path}")
# import csv
# import os
# import matplotlib.pyplot as plt

# def log_data(results, output_path):
#     """Log test results to CSV."""
#     os.makedirs(os.path.dirname(output_path), exist_ok=True)
#     with open(output_path, 'w', newline='') as f:
#         fieldnames = ['tx_power', 'frequency', 'rssi', 'snr']
#         writer = csv.DictWriter(f, fieldnames=fieldnames)
#         writer.writeheader()
#         for result in results:
#             writer.writerow(result)
#     print(f"Results logged to {output_path}")

# def plot_results(results, test_name, output_dir):
#     """Generate a simple plot of results."""
#     os.makedirs(output_dir, exist_ok=True)
#     tx_powers = [r['tx_power'] for r in results]
#     rssis = [r['rssi'] for r in results]
#     plt.figure()
#     plt.plot(tx_powers, rssis, marker='o')
#     plt.xlabel('TX Power (dBm)')
#     plt.ylabel('RSSI (dBm)')
#     plt.title(f'{test_name} Results')
#     plt.grid(True)
#     output_path = f"{output_dir}/{test_name}_plot.png"
#     plt.savefig(output_path)
#     plt.close()
#     print(f"Plot saved to {output_path}")