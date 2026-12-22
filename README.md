# Line-Following Robot with PID Steering Using a Reflectance Sensor Array

![ESP32](https://img.shields.io/badge/Microcontroller-ESP32-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C%2B%2B-orange)
![Simulation](https://img.shields.io/badge/Simulation-Wokwi-green)
![Algorithm](https://img.shields.io/badge/Algorithm-PID-red)
![Status](https://img.shields.io/badge/Status-In%20Development-yellow)

## 1. Project Overview

This project aims to develop an autonomous line-following robot using an ESP32 microcontroller, an IR reflectance sensor array and a PID controller to follow a predefined path accurately and smoothly.

The proposed system includes adaptive speed control, wheel encoder feedback, predictive curve detection, obstacle detection and Bluetooth-based remote control.

The robot is designed to support both automatic and manual operating modes.

## 2. Live Simulation

The control algorithm is implemented using an ESP32 development board in Wokwi.

[Click Here to Run the Wokwi Simulation](https://wokwi.com/projects/484103546493304833)

**Simulation Platform:** Wokwi  
**Microcontroller:** ESP32  
**Programming Language:** Embedded C/C++  
**Control Algorithm:** PID  

## 3. Problem Statement

Conventional line-following robots often operate at a fixed speed and experience unstable movement, sharp turns and deviations from the predefined path.

Basic line-following robots may also lack obstacle detection, actual speed feedback and wireless control.

This project aims to overcome these limitations through PID-based steering, adaptive speed control and continuous sensor feedback.

## 4. Project Objectives

- Achieve accurate and smooth line following using PID control.
- Reduce unwanted zigzag movement and path deviations.
- Automatically increase speed on straight paths.
- Reduce speed during curves.
- Maintain desired wheel speed using encoder feedback.
- Detect upcoming curves using additional IR sensors.
- Detect obstacles and prevent collisions.
- Enable Bluetooth-based wireless control.
- Support automatic and manual operating modes.

## 5. Key Features

| Feature | Description |
|---|---|
| PID Steering | Provides smooth and accurate steering corrections. |
| IR Reflectance Sensing | Detects the position of the line. |
| Adaptive Speed Control | Adjusts speed according to path conditions. |
| Wheel Encoder Feedback | Measures wheel speed and provides feedback. |
| Predictive Curve Detection | Detects upcoming curves using additional IR sensors. |
| Obstacle Detection | Detects obstacles using an ultrasonic sensor. |
| Bluetooth Control | Proposed wireless speed and direction control. |
| Dual Operating Modes | Proposed automatic and manual operation. |

## 6. Hardware Requirements

| Component | Purpose |
|---|---|
| ESP32 Microcontroller | Sensor processing, motor control and wireless communication |
| 8-Channel IR Reflectance Sensor Array | Line position detection |
| Additional IR Sensor Array | Predictive curve detection |
| Motor Driver | Motor speed and direction control |
| DC Geared Motors | Robot movement |
| Wheel Encoders | Wheel speed measurement |
| HC-SR04 Ultrasonic Sensor | Obstacle detection and distance measurement |
| Battery | Power supply |
| Chassis and Wheels | Mechanical structure |
| Connecting Wires | Electrical connections |

## 7. Software Requirements

- Arduino IDE
- VS Code with PlatformIO
- Wokwi Simulator
- Embedded C/C++
- ESP32 Board Package
- Serial Monitor
- Compatible Bluetooth Controller Application

## 8. System Architecture

```mermaid
flowchart TD
    A[8-Channel IR Sensor Array] --> B[ESP32 Microcontroller]
    C[Additional IR Sensor Array] --> B
    D[Ultrasonic Sensor] --> B
    E[Wheel Encoders] --> B
    F[Bluetooth Commands - Proposed] --> B
    B --> G[Line Position Calculation]
    G --> H[Error Calculation]
    H --> I[PID Controller]
    I --> J[Adaptive Speed and PWM Control]
    J --> K[Motor Driver]
    K --> L[Left Motor]
    K --> M[Right Motor]
    L --> N[Robot Movement]
    M --> N
    N --> A
    L --> E
    M --> E
```

## 9. Working Principle

1. The IR reflectance sensor array detects the black line on the surface.
2. The ESP32 reads the sensor values and calculates the line position.
3. The difference between the desired position and actual position is calculated as the error.
4. The PID controller calculates the required steering correction.
5. PWM signals adjust the speed of the left and right motors.
6. The motor driver operates the motors according to the control signals.
7. Wheel encoders provide speed feedback.
8. Additional IR sensors detect upcoming curves.
9. The ultrasonic sensor continuously monitors obstacle distance.
10. The robot continuously adjusts its movement based on sensor feedback.

## 10. PID Controller

PID stands for Proportional, Integral and Derivative.

The PID controller minimizes the difference between the desired line position and the actual line position.

### PID Equation

```text
Correction = Kp × Error
           + Ki × Integral of Error
           + Kd × Derivative of Error
```

| Parameter | Function |
|---|---|
| Kp - Proportional Gain | Corrects the present position error. |
| Ki - Integral Gain | Corrects accumulated past errors. |
| Kd - Derivative Gain | Reduces sudden changes and oscillations. |

### Initial PID Parameters

| Parameter | Value |
|---|---:|
| Kp | 15 |
| Ki | 0.1 |
| Kd | 0.5 |

These values are initial simulation parameters and may require further tuning during physical implementation.

### Motor Speed Adjustment

```text
Left Motor Command  = Base Speed + Correction
Right Motor Command = Base Speed - Correction
```

Motor commands are limited to the supported PWM range.

The correction sign depends on the sensor arrangement and motor orientation.

## 11. IR Sensor Array

The primary IR sensor array consists of eight sensors used to determine the position of the line.

Each sensor is assigned a position weight.

| Sensor | Position Weight |
|---|---:|
| IR1 | -7 |
| IR2 | -5 |
| IR3 | -3 |
| IR4 | -1 |
| IR5 | +1 |
| IR6 | +3 |
| IR7 | +5 |
| IR8 | +7 |

The weighted sensor readings are used to calculate the line position and steering error.

A negative error indicates that the detected line is toward the left, while a positive error indicates that it is toward the right.

## 12. Additional Features

### 12.1 Adaptive Speed Control

The robot automatically adjusts its base speed depending on the magnitude of the line position error.

| Path Condition | Base PWM Value |
|---|---:|
| Straight or nearly straight path | 200 |
| Moderate curve | 150 |
| Sharp curve | 100 |

This helps improve movement efficiency while maintaining stability.

### 12.2 Wheel Encoder Feedback

Wheel encoders measure the rotational speed of the wheels.

The controller compares the desired speed with the measured speed and adjusts the PWM commands accordingly.

This technique is intended to maintain consistent wheel speed under changing operating conditions.

### 12.3 Predictive Curve Detection

An additional four-channel IR sensor array is positioned ahead of the primary sensor array in the proposed hardware design.

The additional sensors detect upcoming changes in the path, allowing the robot to reduce its speed before entering a curve.

### 12.4 Obstacle Detection

The HC-SR04 ultrasonic sensor measures the distance between the robot and nearby obstacles.

The current control algorithm stops the motor outputs when an obstacle is detected at a distance of 20 cm or less.

The motor outputs are also stopped if the distance measurement times out.

Gradual speed reduction before stopping is a proposed improvement.

### 12.5 Bluetooth-Based Remote Control

The ESP32 supports wireless communication through its built-in Bluetooth capability.

A compatible smartphone application is proposed to control the robot's speed and direction.

This eliminates the need to develop a separate mobile application.

## 13. Operating Modes

### Automatic Mode

The robot is designed to independently follow a predefined path using:

- IR reflectance sensing
- PID steering control
- Adaptive speed control
- Wheel encoder feedback
- Predictive curve detection
- Obstacle detection

### Manual Mode

The proposed manual mode allows the robot to be controlled through a smartphone using Bluetooth.

Planned commands include:

- Forward
- Backward
- Left
- Right
- Increase speed
- Decrease speed
- Stop

## 14. Wokwi Simulation Components

| Component | Simulation Purpose |
|---|---|
| ESP32 DevKit V1 | Executes the control algorithm |
| 8 Slide Switches | Represent primary IR sensor readings |
| 4 Slide Switches | Represent predictive IR sensor readings |
| 2 LEDs | Represent left and right motor PWM outputs |
| 2 Resistors | Limit LED current |
| 2 Clock Generators | Generate simulated wheel encoder pulses |
| HC-SR04 | Provides obstacle distance measurements |
| Serial Monitor | Displays sensor readings and control outputs |

## 15. ESP32 Pin Configuration

### Primary IR Sensor Array

| Sensor | GPIO Pin |
|---|---:|
| IR1 | GPIO 13 |
| IR2 | GPIO 14 |
| IR3 | GPIO 27 |
| IR4 | GPIO 26 |
| IR5 | GPIO 25 |
| IR6 | GPIO 33 |
| IR7 | GPIO 32 |
| IR8 | GPIO 23 |

### Predictive IR Sensor Array

| Sensor | GPIO Pin |
|---|---:|
| Predictive IR1 | GPIO 16 |
| Predictive IR2 | GPIO 17 |
| Predictive IR3 | GPIO 21 |
| Predictive IR4 | GPIO 22 |

### Motor, Encoder and Ultrasonic Connections

| Component | GPIO Pin |
|---|---:|
| Left Motor PWM | GPIO 18 |
| Right Motor PWM | GPIO 19 |
| Left Wheel Encoder | GPIO 34 |
| Right Wheel Encoder | GPIO 35 |
| Ultrasonic Trigger | GPIO 4 |
| Ultrasonic Echo | GPIO 5 |

The pin configuration represents the current Wokwi simulation.

## 16. Repository Structure

```text
ESP32-PID-Line-Following-Robot/
│
├── README.md
├── sketch.ino
├── diagram.json
└── wokwi-project
```

| File | Description |
|---|---|
| README.md | Project documentation |
| sketch.ino | ESP32 control algorithm and program |
| diagram.json | Wokwi circuit configuration |
| wokwi-project | Wokwi project information |

## 17. How to Run the Simulation

1. Open the Wokwi simulation link provided above.
2. Click the Start Simulation button.
3. Change the primary IR switches to simulate different line positions.
4. Observe the PID correction and motor PWM outputs.
5. Change the additional IR switches to simulate upcoming curves.
6. Adjust the ultrasonic sensor distance to simulate obstacles.
7. Open the Serial Monitor to observe sensor readings, errors, PWM values and wheel RPM.

## 18. Implementation Status

| Feature | Current Status |
|---|---|
| ESP32 Circuit Simulation | Implemented |
| IR Sensor Input Processing | Implemented |
| Line Position Calculation | Implemented |
| PID Steering Algorithm | Implemented |
| PWM Motor Control | Implemented in simulation |
| Adaptive Speed Control | Implemented |
| Encoder Pulse Counting | Implemented |
| Wheel RPM Calculation | Implemented |
| Encoder-Based Speed Correction | Implemented in code |
| Predictive Curve Detection | Implemented in code |
| Ultrasonic Obstacle Stopping | Implemented in code |
| Serial-Based Manual Control | Added; testing pending |
| Bluetooth Remote Control | Planned |
| Physical Hardware Assembly | Pending |
| Physical Track Testing | Pending |

### Simulation Limitations

- Slide switches represent digital IR sensor readings.
- LEDs represent motor PWM outputs rather than actual motors.
- Clock generators provide independent encoder pulses.
- Physical closed-loop speed regulation has not yet been validated.
- Actual robot movement, Bluetooth communication and hardware performance require physical testing.

## 19. Improvements Over Basic Line-Following Robots

| Basic Line-Following Robot | Proposed Robot |
|---|---|
| Basic path following | PID-based steering |
| Fixed speed | Adaptive speed control |
| No wheel speed feedback | Encoder-based feedback |
| Reactive curve detection | Predictive curve detection |
| Automatic operation only | Automatic and manual modes |
| No wireless control | Bluetooth-based control |
| No obstacle handling | Ultrasonic obstacle detection |
| Limited steering stability | Continuous PID correction |

## 20. Testing and Performance Evaluation

| Parameter | Evaluation Method |
|---|---|
| Line-Following Accuracy | Measure deviation from the predefined path |
| Steering Stability | Observe zigzag movement and oscillations |
| Curve Handling | Test movement through different curves |
| Speed Control | Compare desired and measured wheel speeds |
| Obstacle Detection | Test stopping at different distances |
| Bluetooth Control | Verify wireless command response |
| Overall Performance | Evaluate the integrated robot on a physical track |

## 21. Applications

- Industrial automation
- Warehouse transportation
- Automated guided vehicles
- Material handling systems
- Educational robotics
- Autonomous navigation
- Smart transportation systems

## 22. Expected Outcomes

- Accurate and smooth line following.
- Reduced zigzag movement.
- Improved steering stability.
- Automatic speed adjustment.
- Improved curve handling.
- Safe obstacle detection and stopping.
- Wireless speed and direction control.
- Flexible automatic and manual operation.

## 23. Future Scope

- Automatic PID parameter tuning.
- Self-learning track optimization.
- Battery level monitoring.
- Real-time OLED display.
- Junction detection and route selection.
- Improved autonomous navigation.
- Wireless performance monitoring.
- Gradual obstacle-based speed reduction.

## 24. Team Members

| S.No. | Name | Roll Number |
|---:|---|---|
| 1 | Paridhi | 2510040024 |
| 2 | Sanvitha | 2510040025 |
| 3 | Vanshika | 2510040034 |
| 4 | Soujanya | 2510040047 |
| 5 | Shreeneeka | 2510040105 |

**University:** KL University

## 25. Conclusion

This project combines ESP32-based control, PID steering, IR reflectance sensing, adaptive speed control, wheel encoder feedback, predictive curve detection and obstacle detection to develop an intelligent line-following robot.

The proposed system aims to improve navigation accuracy, movement stability, safety and flexibility while supporting autonomous and manual operation.

---

**Developed by students of KL University.**
