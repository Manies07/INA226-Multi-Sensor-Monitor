# INA226 Multi-Sensor Monitoring System

## Project Overview
A voltage, current, and power monitoring system developed using the **Arduino Mega 2560** and INA226 power-monitoring sensors.

The project aims to monitor multiple electrical loads independently through the I²C communication protocol, with support for up to ten INA226 sensors.

## Objectives
- Measure bus voltage, shunt voltage, current, and power.
- Interface INA226 sensors with Arduino Mega 2560.
- Assign individual I²C addresses to multiple sensors.
- Monitor multiple sensors using a coordinated measurement schedule.
- Detect and report individual sensor communication failures.
- Ensure an unresponsive sensor does not unnecessarily interrupt monitoring of the remaining sensors.

## Hardware Requirements
- Arduino Mega 2560
- INA226 current and power-monitoring modules (up to 10)
- Jumper wires
- Breadboard
- External power supply and electrical loads (for later testing)

## Development Stages

### Stage 1 – Single Sensor
- I²C communication setup
- INA226 device identification
- Register configuration
- Voltage, current, and power measurement
- Sensor fault detection

### Stage 2 – Multi-Sensor Integration
- Integration of ten INA226 sensors
- Individual I²C address configuration
- Coordinated measurement scheduling
- Independent sensor status monitoring
- Error handling and fault reporting

## Communication
- Protocol: I²C
- Controller: Arduino Mega 2560
- SDA: Pin 20
- SCL: Pin 21

## Current Development Status
**Stage 1 – Single Sensor**

Software preparation and initial communication testing.

Hardware validation is pending.

## Important Technical Note
The INA226 modules use shunt resistors to measure current. The selected module's shunt resistance, power rating, and current limits must be verified before connecting motor loads.

## Repository Structure
```text
INA226-Multi-Sensor-Monitor/
│
├── README.md
├── Single_Sensor/
│   └── ina226_single_sensor.ino
│
└── Multi_Sensor/
    └── ina226_multi_sensor.ino
```

## Future Scope
- Real-time serial monitoring
- Sensor fault diagnostics
- Motor current monitoring
- Rover electrical-system monitoring

---
Developed as an embedded systems project using Arduino and INA226 sensors.
