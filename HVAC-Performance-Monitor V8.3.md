# HVAC-Performance-Monitor V8.3
// www.kreativekiste.de

Comprehensive monitoring and diagnostic tool for heat pumps and air conditioning units.

## Advanced Features
- **Cycle Tracking**: Counts compressor starts and calculates average "Starts per Hour" to monitor system wear.
- **Software Sensor Mapping**: Reorder your DS18B20 sensors via code without touching the wiring.
- **Precise Power Metering**: Calibrated current sensing with noise filtering (< 0.5A).
- **Energy Statistics**: Daily and weekly kWh tracking (auto-reset at midnight).
- **Redundant Safety**: Hardware Watchdog (WDT) and ESP32-Firmware 0.6.0 support.

## Quick Start
1. Flash all 5 `.ino` files to your Arduino UNO R4 WiFi.
2. Open the serial monitor to check for WiFi and Sensor status.
3. Access the Dashboard at `http://192.168.0.50/`.
4. Check `http://192.168.0.50/stats` for performance data and cycle counts.

## Technical Structure
- `main.ino`: Global settings, pin definitions, and sensor mapping.
- `a_sensors.ino`: Calibrated measurement logic and auto-detection.
- `b_webpages.ino`: Responsive UI with Chart.js integration.
- `c_webserver.ino`: Request routing and CSV log delivery.
- `d_stats.ino`: Math engine for energy and cycle counting.

---
Developed for the HVAC community. Free for personal and educational use.