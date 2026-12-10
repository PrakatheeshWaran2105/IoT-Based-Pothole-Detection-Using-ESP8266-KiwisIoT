# IoT-Based-Pothole-Detection-Using-ESP8266-KiwisIoT
An IoT-based pothole detection prototype using NodeMCU ESP8266 and MPU6050 to detect sudden road vibrations, identify possible pothole events, and monitor sensor data through the KiwisIoT cloud dashboard.

## About the Project

Potholes and damaged roads can affect transportation safety and cause vehicle damage.

This project uses an MPU6050 accelerometer and gyroscope sensor to monitor road vibrations and detect sudden acceleration changes.

The NodeMCU ESP8266 processes the sensor readings and classifies road conditions into three levels:

- Normal – Low vibration.
- Warning – Moderate vibration.
- Pothole Event – Sudden high-impact vibration.

When a possible pothole event is detected, an active buzzer provides a local alert. The ESP8266 also uploads sensor readings and detection status to the KiwisIoT cloud dashboard through Wi-Fi.

## Components Required

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| MPU6050 Sensor | 1 |
| Active Buzzer Module | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## Component Connections

### MPU6050 to NodeMCU ESP8266

| MPU6050 Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | D2 (GPIO4) |
| SCL | D1 (GPIO5) |

### Active Buzzer to NodeMCU ESP8266

| Buzzer Pin | NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| I/O or S | D5 (GPIO14) |

**Note:** Check the buzzer module's voltage and current requirements. Use a suitable driver if required.

## Working Process

1. The MPU6050 continuously measures acceleration along the X, Y, and Z axes.
2. The NodeMCU ESP8266 reads the sensor data using I2C communication.
3. The ESP8266 processes the acceleration readings to calculate vibration intensity.
4. The system compares vibration intensity against configured thresholds.
5. Road conditions are classified into Normal, Warning, or Pothole Event.
6. When a possible pothole event is detected, the active buzzer is activated.
7. The ESP8266 sends sensor readings and detection status to the KiwisIoT cloud dashboard through Wi-Fi.

## KiwisIoT Dashboard Output

The project uses the following dashboard channels:

| Channel | Parameter | Description |
|---|---|---|
| 0 | X Acceleration | Acceleration along the X-axis |
| 1 | Y Acceleration | Acceleration along the Y-axis |
| 2 | Z Acceleration | Acceleration along the Z-axis |
| 3 | Vibration Intensity | Calculated vibration level |
| 4 | Pothole Detection Status | 0 = Normal, 1 = Warning, 2 = Pothole Event |

The KiwisIoT dashboard allows users to monitor acceleration changes, vibration intensity, and possible pothole events remotely.

## Project Applications

- Smart road monitoring prototypes.
- Vehicle-based pothole detection experiments.
- Road maintenance monitoring demonstrations.
- Smart city infrastructure projects.
- Transportation safety research prototypes.
- IoT and embedded systems educational projects.

## Conclusion

This project demonstrates how NodeMCU ESP8266 and the MPU6050 sensor can be used to detect sudden road disturbances.

By integrating the system with KiwisIoT, users can monitor sensor readings and possible pothole events remotely. The active buzzer provides a local alert when high-impact vibration is detected.

**Note:** This is an educational vibration-based prototype. Speed bumps, vehicle movement, and other road disturbances can also generate high vibration readings. Proper sensor mounting and threshold calibration are necessary. GPS is not included, so geographical pothole locations are not recorded.

## Project Link:https://www.hackster.io/prakatheesh2105/iot-based-pothole-detection-using-esp8266-kiwisiot-44ebf6

KiwisIoT Platform: https://kiwisiot.in/

## Learn More

Explore more IoT projects and hardware experiments:

https://github.com/Kiwistron/KiwisIoT-Projects

**Build. Connect. Monitor with KiwisIoT!**
