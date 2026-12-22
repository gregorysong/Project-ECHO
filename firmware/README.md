# Project ECHO — Firmware

Embedded firmware developed for the ESP32 using C++ and the
Arduino IDE.

## Firmware Revision History

| Version | Description |
|---------|-------------|
| V1 | Initial analog signal acquisition and tap detection |
| V2 | Multi-tap gesture recognition and classification |
| V3 | Bluetooth Low Energy HID media control |
| V4 | Four-tap enable/disable functionality |

## Hardware Configuration

| Component | GPIO |
|-----------|------|
| PZT Signal Input | GPIO 4 |
| LED Indicator | GPIO 23 |

## Development Environment

- Arduino IDE
- ESP32 Arduino Core
- NimBLE-Arduino

## Current Gesture Mapping

| Tap Count | Function |
|-----------|----------|
| 1 | Play / Pause |
| 2 | Next Track |
| 3 | Previous Track |
| 4 | Enable / Disable Media Controls |
