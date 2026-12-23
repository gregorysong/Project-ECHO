# Experimental Data

This directory contains experimental measurements collected
during the development of Project ECHO using an oscilloscope
and piezoelectric sensors.

## Experimental Objectives

- Characterize piezoelectric voltage generation
- Investigate the relationship between tap intensity and voltage
- Evaluate the influence of tapping distance
- Identify unintended mechanical interference
- Inform analog circuit and firmware design

## Replacement Sensor Results

### Tap Intensity

| Intensity | Trials | Mean Vpp (mV) | Standard Deviation (mV) |
|-----------|--------|---------------|-------------------------|
| Light | 5 | 69.72 | 5.34 |
| Normal | 5 | 117.80 | 14.04 |
| Firm | 5 | 218.40 | 22.02 |

![Tap Intensity Results](tap_intensity.png)

### Distance Characterization

| Distance | Trials | Oscilloscope Trigger Rate |
|----------|--------|---------------------------|
| 1 inch | 10 | 100% |
| 3 inches | 10 | 80% |

### Environmental Interference

| Mechanical Input | Recorded Vpp Range (mV) |
|------------------|-------------------------|
| Keyboard Typing | No Trigger |
| Mouse Clicking | No Trigger |
| Placing Phone on Desk | 98.9–221 |
| Resting Hands on Desk | 208–269 |

## Key Findings

Experimental measurements demonstrated that increasing tap
intensity generally produced greater peak-to-peak voltage.

Unintended mechanical disturbances produced overlapping
voltage amplitudes with intentional tapping events,
motivating the incorporation of temporal gesture recognition.

Oscilloscope trigger rates represent sensor characterization
results and do not establish end-to-end system accuracy.
