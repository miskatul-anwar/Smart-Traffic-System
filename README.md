# 🚦 Mini Traffic Light with Smart Pedestrian Gate

An intelligent Arduino-based traffic control system that simulates real-world traffic management with pedestrian detection, automated gate control, and visual countdown display.

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Components Required](#components-required)
- [Circuit Diagram](#circuit-diagram)
- [How It Works](#how-it-works)
- [Installation & Setup](#installation--setup)
- [Usage](#usage)
- [Code Structure](#code-structure)
- [Future Enhancements](#future-enhancements)
- [License](#license)

## 🎯 Overview

This project implements a smart traffic light system designed for the **Microprocessors and Embedded Systems Lab (CSE416)** at the University of Chittagong. It combines multiple sensors and actuators to create an automated pedestrian crossing system that prioritizes safety and efficiency.

## ✨ Features

- **🚗 Traffic Light Control**: RGB LED system simulating real traffic signals
- **👤 Pedestrian Detection**: HC-SR04 ultrasonic sensor detects approaching pedestrians
- **🚧 Automated Gate**: SG90 servo motor controls physical barrier
- **⏱️ Countdown Timer**: 7-segment display shows crossing time remaining
- **🔊 Audio Feedback**: Buzzer provides audible alerts during pedestrian phase
- **🔄 Automatic Cycling**: Seamless transition between traffic and pedestrian modes

## 🧰 Components Required

| Component | Quantity | Specification |
|-----------|----------|---------------|
| Arduino UNO R3 | 1 | Microcontroller board |
| HC-SR04 Ultrasonic Sensor | 1 | Distance measurement |
| LEDs | 3 | Red, Yellow, Green |
| SG90 Servo Motor | 1 | 180° rotation |
| Buzzer | 1 | Active/Passive 5V |
| 7-Segment Display | 1 | Common Cathode |
| Resistors | 7+ | 220Ω |
| Breadboard | 1 | Full-size recommended |
| Jumper Wires | Assorted | Male-to-male |

## 🔌 Circuit Diagram

### Pin Configuration

#### Traffic LEDs
| LED | Arduino Pin | Note |
|-----|-------------|------|
| Red | D2 | Stop signal |
| Yellow | D3 | Warning signal |
| Green | D4 | Go signal |

#### HC-SR04 Ultrasonic Sensor
| Pin | Arduino Pin |
|-----|-------------|
| VCC | 5V |
| TRIG | D5 |
| ECHO | D6 |
| GND | GND |

#### SG90 Servo Motor
| Wire | Arduino Pin |
|------|-------------|
| Orange (Signal) | D9 (PWM) |
| Red (VCC) | 5V |
| Brown (GND) | GND |

#### Buzzer
| Terminal | Arduino Pin |
|----------|-------------|
| Positive | D7 |
| Negative | GND |

#### 7-Segment Display (Common Cathode)
| Segment | Arduino Pin |
|---------|-------------|
| a | D8 |
| b | D10 |
| c | D11 |
| d | D12 |
| e | D13 |
| f | A0 |
| g | A1 |
| COM | GND (via 220Ω) |

> **Note**: Use 220Ω current-limiting resistors for all LEDs and 7-segment display segments.

## 🔄 How It Works

### State Machine Logic

1. **Idle State (Green Light)**
   - Green LED illuminated
   - Servo gate in open position (90°)
   - Continuous distance monitoring via ultrasonic sensor
   
2. **Pedestrian Detected (Distance < 20cm)**
   - System enters warning phase
   - Yellow LED activates for 2 seconds
   
3. **Stop Phase (Red Light)**
   - Red LED illuminated
   - Servo rotates to closed position (0°)
   - Countdown begins on 7-segment display (9→0)
   - Buzzer beeps once per second
   
4. **Return to Idle**
   - Countdown completes
   - Gate reopens
   - Green light resumes

### Distance Calculation

The HC-SR04 sensor uses ultrasonic waves to measure distance:

```
Distance (cm) = (Duration × Speed of Sound) / 2
Distance (cm) = (Duration × 0.034) / 2
```

## 🚀 Installation & Setup

### Software Requirements

1. **Arduino IDE** (v1.8.x or later)
   - Download from: https://www.arduino.cc/en/software

2. **Required Libraries**
   ```cpp
   #include <Servo.h>  // Built-in library
   ```

### Hardware Setup

1. **Power Considerations**
   - For stable operation, consider using external 5V power supply
   - USB power may be insufficient when servo is under load
   
2. **Assembly Steps**
   - Mount Arduino on breadboard
   - Connect all components according to pin configuration
   - Double-check polarity of LEDs, buzzer, and servo
   - Verify all ground connections are common

### Code Upload

1. Clone or download this repository
2. Open `traffic_light.ino` in Arduino IDE
3. Select **Board**: Arduino UNO
4. Select appropriate **Port**
5. Click **Upload** (Ctrl+U)
6. Open **Serial Monitor** (9600 baud) to view distance readings

## 💻 Usage

### Normal Operation

1. Power on the Arduino
2. System initializes with green light ON
3. Move hand/object within 20cm of sensor
4. Observe the following sequence:
   - Yellow warning light (2s)
   - Red light + gate closes
   - Countdown timer 9→0 with beeps
   - Green light + gate reopens

### Debugging

- **Serial Monitor**: View real-time distance measurements
- **Adjust Sensitivity**: Modify `dist < 20` threshold in code
- **Servo Calibration**: Adjust angles if gate doesn't align properly

## 📂 Code Structure

```cpp
// Main Components:
├── setup()              // Initialize pins and peripherals
├── loop()               // Main state machine
├── readDistance()       // Ultrasonic sensor interface
├── showDigit()          // 7-segment display controller
└── digits[10][7]        // Segment pattern lookup table
```

### Key Functions

- **`readDistance()`**: Triggers ultrasonic pulse and calculates distance
- **`showDigit(int n)`**: Maps digit 0-9 to 7-segment pattern
- **State Management**: Handled in main `loop()` with conditional logic

## 🔮 Future Enhancements

- [ ] Add second 7-segment for two-digit countdown
- [ ] Implement button override for manual pedestrian crossing
- [ ] Add night mode with reduced brightness
- [ ] Integrate IR sensors for vehicle count
- [ ] Implement priority algorithm for emergency vehicles
- [ ] Add LCD display for system status messages
- [ ] Wireless communication between multiple intersections

## 📚 References

- Arduino Official Documentation: https://www.arduino.cc/reference/en/
- HC-SR04 Datasheet: https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf
- SG90 Servo Specifications: http://www.ee.ic.ac.uk/pcheung/teaching/DE1_EE/stores/sg90_datasheet.pdf

## 👥 Project Team

**Submitted by:**  
Miskatul Anwar  
ID: 23701053  
Department of Computer Science and Engineering  
University of Chittagong

**Submitted to:**  
Dr. Atiqur Rahman  
Associate Professor  
Department of Computer Science and Engineering  
University of Chittagong

## 📄 License

This project is developed for educational purposes as part of CSE416 - Microprocessors and Embedded Systems Lab.

---

**Course**: CSE416 - Microprocessors and Embedded Systems Lab  
**Institution**: University of Chittagong  
**Academic Year**: 2024-2025

---

*For questions or issues, please contact: miskatul.anwar@example.com*
