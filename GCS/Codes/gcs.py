from flask import Flask, request, jsonify
import serial
import time
import os
import csv
import json
import sys
import select

PORT='COM13'
BAUD_RATE=9600
device = serial.Serial(PORT, BAUD_RATE, timeout=1)
app = Flask(__name__)

def transmit_data(command):
    try:
        if device.is_open:
            device.close()
        device.open()
        device.write(command.encode())
        print(f"Sent data: {command}")
    except Exception as e:
        print(f"Error: {e}")
    finally:
        if device is not None and device.is_open:
            device.close()

def receive_data():
    telemetry = ""
    try:
        if not device.is_open:
            device.open() 
        if device.is_open:
            while device.readable():
                telemetry += device.read().decode('utf-8')
                if "ss" in telemetry and "ee" in telemetry:
                    start = telemetry.index("ss")+2
                    end = telemetry.index("ee") + 2
                    if len(telemetry[start:end-2])>0:
                        device.close()
                        return telemetry[start:end-2]
                    else:
                        device.close()
                        return None
    except Exception as e:
        print(f"Error: {e}")
    finally:
        if device is not None and device.is_open:
            device.close()

def to_csv(data, filename):
    """Appends a line of data to a CSV file."""
    try:
        file_exists = os.path.isfile(filename)
        with open(filename, 'a', newline='') as csvfile:
            writer = csv.writer(csvfile)
            if not file_exists:
                writer.writerow(["TEAM_ID", "MISSION_TIME", "PACKET_COUNT", "MODE", "STATE", "ALTITUDE", "TEMPERATURE", "PRESSURE", "VOLTAGE", "GYRO_R", "GYRO_P", "GYRO_Y", "ACCEL_R", "ACCEL_P", "ACCEL_Y", "MAG_R", "MAG_P", "MAG_Y", "AUTO_GYRO_ROTATION_RATE", "GPS_TIME", "GPS_ALTITUDE", "GPS_LATITUDE", "GPS_LONGITUDE", "GPS_SATS", "CMD_ECHO", "YAW", "PITCH", "ROLL"])
            writer.writerow(data.split(','))
        print(f"Data appended to {filename}")
    except Exception as e:
        print(f"Error appending to CSV: {e}")

def to_json(data, file_path):
    keys = [
        "TEAM_ID", "MISSION_TIME", "PACKET_COUNT", "MODE", "STATE", "ALTITUDE",
        "TEMPERATURE", "PRESSURE", "VOLTAGE", "GYRO_R", "GYRO_P", "GYRO_Y",
        "ACCEL_R", "ACCEL_P", "ACCEL_Y", "MAG_R", "MAG_P", "MAG_Y",
        "AUTO_GYRO_ROTATION_RATE", "GPS_TIME", "GPS_ALTITUDE",
        "GPS_LATITUDE", "GPS_LONGITUDE", "GPS_SATS", "CMD_ECHO", "YAW", "PITCH", "ROLL"
    ]
    values = data.split(',')
    telemetry_dict = dict(zip(keys, values))

    try:
        if os.path.exists(file_path) and os.path.getsize(file_path) > 0:
            with open(file_path, "r") as file:
                try:
                    telemetry_list = json.load(file)
                except json.JSONDecodeError:
                    telemetry_list = []
        else:
            telemetry_list = []

        telemetry_list.append(telemetry_dict)

        with open(file_path, "w") as file:
            json.dump(telemetry_list, file, indent=4)
        print(f"Data appended to {file_path}")
    except Exception as e:
        print(f"Error appending to JSON: {e}")
    finally:
        print("Finished processing JSON file")

if __name__ == "__main__":
    transmit_data('CMD,3196,CX,ON')
    while True:
        data = receive_data()
        if data is not None:
            to_csv(data, 'Flight_3196.csv')
            to_json(data, 'Flight_3196.json')
            print(data)
        
        time.sleep(0.5)
