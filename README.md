# ATM Security System using NodeMCU ESP8266

## Project Overview
An embedded-based ATM security system developed using the NodeMCU ESP8266. The system integrates RFID authentication and multiple sensors to detect unauthorized access and suspicious physical activity.

When an unauthorized RFID card is detected or the IR/vibration sensors are triggered, the system activates an alarm mechanism using a buzzer, relay-controlled lock and servo-based spray mechanism.

## Objectives
- Implement RFID-based access authentication.
- Detect suspicious physical activity using IR and vibration sensors.
- Provide an alert mechanism for unauthorized access.
- Monitor environmental temperature using the DS18B20 sensor.
- Control security-related hardware through the ESP8266.

## Hardware Components
- NodeMCU ESP8266
- MFRC522 RFID Reader
- RFID Cards/Tags
- IR Sensor
- Vibration Sensor
- Relay Module
- Solenoid Lock
- Servo Motor
- Active Buzzer
- DS18B20 Temperature Sensor

## Software and Libraries
- Arduino IDE
- Embedded C/C++ (Arduino framework)
- SPI
- MFRC522
- Servo
- OneWire
- DallasTemperature

## Working Principle

### 1. RFID Authentication
The MFRC522 RFID reader scans the card and compares its UID with the predefined authorized UID stored in the program.

- Authorized card: Temporarily disarms the monitoring system for 10 seconds.
- Unauthorized card: Activates the security alert mechanism.

### 2. Intrusion Detection
The IR and vibration sensors continuously monitor for suspicious activity while the system is armed.

- IR sensor detects an intrusion condition.
- Vibration sensor detects physical disturbance.
- A triggered sensor activates the alert mechanism.

### 3. Security Alert Mechanism
When an unauthorized event is detected:
- The relay is activated to control the locking mechanism.
- The buzzer generates an audible alert.
- The servo motor moves to 90 degrees to operate the connected spray mechanism.
- After five seconds, the outputs return to their initial states.

### 4. Temperature Monitoring
The DS18B20 sensor measures temperature, and the readings are displayed through the Serial Monitor.

## Implementation
The program is developed using Arduino C/C++ and consists of separate functions for RFID authentication, temperature monitoring and security response.

Key functions:
- `isSameUID()` – Compares scanned RFID UID with stored UID.
- `checkRFID()` – Handles RFID authentication.
- `checkTemperature()` – Reads temperature from DS18B20.
- `triggerAction()` – Activates the security response.
- `loop()` – Continuously monitors RFID, temperature and intrusion sensors.

## Key Features
- RFID-based authentication.
- IR and vibration-based intrusion detection.
- Relay-controlled security mechanism.
- Audible alarm system.
- Servo motor-based response mechanism.
- Temperature monitoring.
- Automatic return to monitoring mode after an alert.

## Applications
- Prototype ATM security systems.
- Access-controlled enclosures.
- Embedded security monitoring applications.
- Restricted-access equipment protection.

## Future Improvements
- Integration of a GSM or Wi-Fi notification system.
- Secure RFID credential management.
- Event logging and remote monitoring.
- Improved sensor and actuator pin allocation.

## Project Status
Developed as an academic embedded systems project.

**Note:** This is a prototype implementation. The hardware configuration and sensor/actuator integration should be validated before deployment. The current source assigns the buzzer and DS18B20 data line to the same GPIO pin (D1), which requires hardware-level resolution.
