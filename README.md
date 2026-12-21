# Smart Beverage Dispenser

An embedded system that combines non-contact capacitive liquid-level sensing with offline voice-based interaction using Infineon PSoC platforms.

## Project Overview

The Smart Beverage Dispenser is designed to monitor the liquid level inside a container and provide touchless interaction through voice commands.

The system uses two development boards:

- **PSoC 4000T Multi-Sense Kit** – Measures liquid level using capacitive sensing and provides LED-based level indication.
- **PSoC Edge E84 AI Kit** – Receives liquid-level data, displays the readings, and processes voice commands locally using a DEEPCRAFT model.

The two boards communicate through an I²C interface.

## System Architecture

```text
       Bottle with Capacitive Sensor
                    |
                    v
          PSoC 4000T Multi-Sense
          - CAPSENSE liquid sensing
          - Level calibration
          - LED indication
                    |
                    | I²C Communication
                    | 400 kbps
                    v
             PSoC Edge E84
          - Level data processing
          - Live level display
          - Voice command recognition
          - DEEPCRAFT voice model
                    |
                    v
             User Interaction
```

## Hardware Requirements

| Component | Purpose |
|---|---|
| Infineon PSoC 4000T Multi-Sense Kit | Capacitive liquid-level sensing |
| Infineon PSoC Edge E84 AI Kit | Voice processing and display |
| Flexible capacitive electrode strip | Liquid-level detection |
| Microphone | Voice input |
| Connecting wires | I²C communication |
| Bottle/container | Liquid-level measurement |

## Software and Tools

- Infineon ModusToolbox
- CAPSENSE Tuner
- DEEPCRAFT Studio / voice model
- Embedded C
- I²C communication
- UART serial debugging

## Working Principle

### 1. Capacitive Liquid-Level Sensing

A flexible capacitive electrode strip is placed around the outer surface of the bottle.

The PSoC 4000T detects changes in capacitance corresponding to the liquid level. The sensor readings are calibrated and converted into a digital level value.

LED indicators provide visual feedback based on the detected level.

### 2. I²C Communication

The PSoC 4000T acts as the I²C slave, while the PSoC Edge E84 acts as the I²C master.

The Edge board periodically reads the 16-bit liquid-level value from the sensing board.

**Communication details:**

| Parameter | Configuration |
|---|---|
| Protocol | I²C |
| Clock frequency | 400 kHz |
| Slave address | 0x24 |
| PSoC 4000T SCL | P2[2] |
| PSoC 4000T SDA | P2[3] |
| PSoC Edge E84 SCL | P8[0] |
| PSoC Edge E84 SDA | P8[1] |

A common ground connection is required between the boards.

### 3. Voice Command Recognition

The PSoC Edge E84 runs an offline DEEPCRAFT voice model on its Cortex-M55 application core.

The voice interface supports:

- Wake-word detection: **"Hey Dispenser"**
- Recognition of a dispensing command.
- Recognition of the requested quantity in steps of 10, from 0 to 100.

Voice processing takes place locally on the device without requiring an internet connection.

### 4. Display

The PSoC Edge E84 displays the live liquid-level readings received from the PSoC 4000T.

Display of the recognised voice-command response is a pending part of the implementation.

## Implementation Status

| Feature | Status |
|---|---|
| Capacitive liquid-level sensing | Completed |
| Liquid-level calibration | Completed |
| LED-based level indication | Completed |
| I²C communication between boards | Completed |
| Live liquid-level display | Completed |
| Offline wake-word detection | Completed |
| Voice command and quantity recognition | Completed |
| Display of voice-command response | Pending |

**Note:** Automatic dispensing using a physical pump or relay and automatic stopping at a target level are not part of the currently completed implementation.

## Repository Purpose

This repository contains the integration code developed for communication and coordination between the PSoC 4000T Multi-Sense Kit and the PSoC Edge E84 AI Kit.

The implementation focuses on combining sensor data acquisition, I²C communication, liquid-level display, and offline voice recognition.

## Team Members

| Name | USN |
|---|---|
| Pavankumar Bill | 01FE23BEC156 |
| Pranjwal Hukkeri | 01FE23BEC217 |
| Brundha Prashant Korishettar | 01FE23BEC019 |

**Project Guide:** Prof. Preeti Pillai
**Infineon Guide:** Mr. Shridhatta Hegde

**Department of Electronics and Communication Engineering**  
KLE Technological University, Hubballi  
Academic Year: 2026–2027

---

## Acknowledgement

We would like to thank KLE Technological University, our project guide, and the Infineon team for their guidance, technical support, and development resources throughout this project.
