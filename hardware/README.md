# Project ECHO — Hardware

The Phase I prototype integrates a piezoelectric sensor,
analog signal conditioning circuitry, and an ESP32
microcontroller on a solderless breadboard.

## Circuit Schematic

![Analog Acquisition Circuit](schematic.png)

## Hardware Components

| Component | Specification | Quantity |
|-----------|---------------|----------|
| Microcontroller | ESP32 Development Board | 1 |
| Piezoelectric Sensor | PZT | 1 |
| Resistor | 5.1 kΩ | 2 |
| Resistor | 10 kΩ | 1 |
| Resistor | 1 MΩ | 1 |
| Diode | 1N4001 | 2 |
| Capacitor | 100 nF | 1 |
| Capacitor | 10 µF | 1 |
| LED | Status Indicator | 1 |
| Breadboard | Solderless | 1 |

## Circuit Design

### Voltage Biasing

Two 5.1 kΩ resistors establish a nominal 1.65 V reference
from the ESP32's 3.3 V supply, allowing bipolar sensor
signals to be measured relative to a positive baseline.

### Signal Conditioning

A 10 kΩ series resistor limits transient current, while
a 1 MΩ resistor provides a DC return path to the bias
reference.

Two opposing diodes limit voltage excursions relative
to the bias reference. Capacitors stabilize the bias
voltage.

## Pin Configuration

| ESP32 Pin | Function |
|-----------|----------|
| GPIO 4 | Analog sensor input |
| GPIO 23 | LED status indicator |
| 3V3 | Circuit supply |
| GND | Common ground |

## Electrical Characteristics

| Parameter | Value |
|-----------|-------|
| Supply Voltage | 3.3 V |
| Theoretical Bias Voltage | 1.65 V |
| Recorded Baseline Voltage | 1.65342 V |
| ADC Resolution | 12-bit |
| Detection Threshold | 40 mV |

## Breadboard Prototype

<p align="center">
  <img src="../prototype.png" width="450">
</p>

## Future Development

Phase II will transition the breadboard prototype into
a custom printed circuit board designed using KiCad.
