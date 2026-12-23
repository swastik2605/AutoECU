
import csv
from collections import Counter

SENSOR_NAMES = {
    0: "Engine Temperature",
    1: "Vehicle Speed",
    2: "Battery Voltage",
    3: "Fuel Level"
}

FAULT_NAMES = {
    0: "No Fault",
    1: "Invalid Sensor",
    2: "Engine Overheat",
    3: "Overspeed",
    4: "Low Battery",
    5: "Low Fuel"
}


def analyze_logs(filename):
    valid_readings = 0
    invalid_readings = 0
    total = 0
    faults = Counter()

    print("\n========== AutoECU LOG ANALYZER ==========")

    try:
        with open(filename, "r", newline="") as file:
            reader = csv.DictReader(file)

            for row in reader:
                total += 1

                sensor_id = int(row["sensor_type"])
                value = float(row["value"])
                valid = int(row["valid"])
                fault_id = int(row["diagnostic_code"])

                # Count valid and invalid sensor readings
                if valid:
                    valid_readings += 1
                else:
                    invalid_readings += 1

                sensor = SENSOR_NAMES.get(sensor_id, "Unknown")
                fault = FAULT_NAMES.get(fault_id, "Unknown")

                print(f"\nSensor: {sensor}")
                print(f"Value: {value}")
                print(f"Valid: {'Yes' if valid else 'No'}")
                print(f"Diagnostic: {fault}")

                if fault_id != 0:
                    faults[fault] += 1

        print("\n========== SUMMARY ==========")
        print(f"Total sensor readings: {total}")
        print(f"Valid readings: {valid_readings}")
        print(f"Invalid readings: {invalid_readings}")
        print(f"Fault events: {sum(faults.values())}")

        if faults:
            print("\nDetected issues:")
            for fault, count in faults.items():
                print(f"{fault}: {count}")
        else:
            print("No diagnostic faults detected.")

    except FileNotFoundError:
        print("Error: ECU log file not found.")
    except (ValueError, KeyError) as error:
        print(f"Invalid log data: {error}")
    except OSError as error:
        print(f"File error: {error}")


if __name__ == "__main__":
    analyze_logs("ecu_log.csv")
