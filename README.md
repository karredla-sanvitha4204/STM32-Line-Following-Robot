Line-Following Robot with PID Steering Using a Reflectance Sensor Array
1. Project Overview
This project aims to develop an autonomous line-following robot using an ESP32 microcontroller, an IR reflectance sensor array and a PID controller to follow a predefined path accurately and smoothly.

The proposed system includes adaptive speed control, wheel encoder feedback, predictive curve detection, obstacle detection and Bluetooth-based remote control. The robot is designed to support both automatic and manual operating modes.
2. Problem Statement
Conventional line-following robots often operate at a fixed speed and experience unstable movement, sharp turns and deviations from the predefined path.

Basic line followers may also lack obstacle detection, actual speed feedback and wireless control.

This project aims to overcome these limitations by implementing PID-based steering, adaptive speed control and continuous sensor feedback.
3. Objectives
- Achieve accurate and smooth line following using PID control.
- Reduce unwanted zigzag movement and path deviations.
- Automatically increase speed on straight paths and reduce speed during curves.
- Maintain user-defined speed using wheel encoder feedback.
- Detect upcoming curves using additional IR sensors.
- Detect obstacles and automatically reduce speed or stop.
- Enable Bluetooth-based wireless control.
- Support automatic and manual operating modes.
4. Hardware Requirements
Component	Purpose
ESP32 Microcontroller	Sensor processing, motor control and wireless communication
8-Channel IR Reflectance Sensor Array	Line position detection
Additional IR Sensor Array	Predictive curve detection
Motor Driver	Motor speed and direction control
DC Geared Motors	Robot movement
Wheel Encoders	Actual wheel speed measurement
Ultrasonic Sensor	Obstacle detection and distance measurement
Battery	Power supply
Chassis and Wheels	Mechanical structure
Connecting Wires	Electrical connections
5. Software Requirements
- Arduino IDE / VS Code with PlatformIO
- Wokwi (ESP32 software simulation)
- Embedded C/C++
- ESP32 Board Package
- Serial Monitor
- Existing Bluetooth Controller Application
6. Techniques Used
Technique	Description
IR Reflectance Sensing	Detects the line based on infrared light reflection.
Sensor Data Processing	Determines the position of the line.
PID Control	Calculates steering corrections to minimize position error.
PWM Control	Adjusts motor power by varying the duty cycle.
Differential Drive	Controls direction by varying left and right wheel speeds.
Adaptive Speed Control	Adjusts speed according to path conditions.
Closed-Loop Speed Control	Maintains desired speed using encoder feedback.
Bluetooth Communication	Enables wireless control through a smartphone.
7. System Architecture
           IR Reflectance Sensor Array
                       |
                       v
              ESP32 Microcontroller
                       |
                       v
             Line Position Calculation
                       |
                       v
                Error Calculation
                       |
                       v
                 PID Controller
                       |
                       v
                PWM Motor Control
                       |
                       v
                   Motor Driver
                  /            \
                 v              v
            Left Motor      Right Motor
                  \            /
                   v          v
                  Robot Movement
                       |
                       v
                Continuous Feedback

Additional inputs to the ESP32 include:
- Wheel encoder feedback
- Additional IR sensor array
- Ultrasonic distance measurements
- Bluetooth commands
These inputs are used to improve speed control, obstacle handling and operating mode selection.
8. Working Principle
1. The IR reflectance sensor array detects the black line on the surface.
2. The ESP32 reads the sensor values and calculates the line position.
3. The difference between the desired position and actual position is calculated as the error.
4. The PID controller calculates the required steering correction.
5. PWM signals are generated to adjust the speed of the left and right motors.
6. The motor driver operates the motors according to the control signals.
7. The robot continuously monitors its position and corrects its movement.
8. Additional sensors provide feedback for adaptive speed control and obstacle detection.
9. PID Controller
PID stands for Proportional, Integral and Derivative.

The PID controller minimizes the difference between the desired line position and the actual line position.
PID Equation
Correction = Kp × Error
           + Ki × Integral of Error
           + Kd × Derivative of Error

Where:
- Kp = Proportional gain
- Ki = Integral gain
- Kd = Derivative gain
Proportional Control (P)
Corrects the present position error. A larger error produces a larger steering correction.
Integral Control (I)
Corrects accumulated past errors and helps reduce continuous position deviation.
Derivative Control (D)
Responds to the rate of change of error and helps reduce sudden movements and oscillations.
Motor Speed Adjustment
Left Motor Command  = Base Speed + Correction
Right Motor Command = Base Speed - Correction

The correction sign depends on the sensor arrangement and motor orientation. Motor commands are limited to the supported PWM range.

Proper tuning of PID parameters helps achieve smooth and stable line following.
10. Proposed Additional Features
10.1 Automatic Speed Adjustment
The robot automatically increases its speed on straight paths and reduces its speed during curves.

This helps improve movement efficiency while maintaining stability.
10.2 User-Defined Speed Control
Wheel encoders measure the actual speed of the wheels.

The controller compares the measured speed with the desired speed and adjusts the PWM signals to maintain the required speed within safe operating limits.
10.3 Predictive Curve Detection
An additional IR sensor array is positioned ahead of the primary sensor array.

The sensor readings are used to estimate upcoming changes in the path. This allows the robot to reduce its speed before entering a curve.
10.4 Intelligent Obstacle Detection
An ultrasonic sensor measures the distance between the robot and nearby obstacles.

The robot gradually reduces its speed when approaching an obstacle and stops when the distance reaches a predefined safety limit.
10.5 Bluetooth-Based Remote Control
The ESP32 receives wireless commands from a compatible Bluetooth controller application.

An existing mobile application can be used without developing a separate application.
11. Operating Modes
Automatic Mode
The robot is designed to independently follow the predefined path using:
- IR reflectance sensing
- PID steering control
- Adaptive speed control
- Wheel encoder feedback
- Obstacle detection
Manual Mode
The robot is designed to be controlled wirelessly using a smartphone.

Proposed supported commands include:
- Forward
- Backward
- Left
- Right
- Increase speed
- Decrease speed
- Stop
12. Implementation Stages
1. Literature survey and problem identification.
2. Component selection.
3. System architecture design and software simulation.
4. Hardware assembly.
5. Sensor and motor interfacing.
6. IR sensor calibration.
7. Basic line-following implementation.
8. PID implementation and tuning.
9. PWM-based motor control.
10. Encoder-based speed control.
11. Predictive curve detection.
12. Ultrasonic obstacle detection.
13. Bluetooth communication.
14. System integration.
15. Testing and performance evaluation.
13. Proposed Improvements Over Basic Line Followers
Basic Line-Following Robot	Proposed Line-Following Robot
Basic path following	PID-based smooth steering
Fixed speed setting	Adaptive speed control
No actual speed feedback	Encoder-based speed feedback
Reactive curve detection	Predictive curve detection
Automatic operation only	Automatic and manual modes
No wireless control	Bluetooth-based remote control
No obstacle handling	Distance-based slowdown and stopping
Limited movement stability	Improved steering stability through feedback
14. Testing and Performance Evaluation
The robot will be evaluated based on the following parameters:
Parameter	Evaluation Method
Line-following accuracy	Measure deviation from the predefined path
Steering stability	Observe zigzag movement and oscillations
Curve handling	Test movement through different curves
Speed control	Compare desired and measured wheel speeds
Obstacle detection	Test slowdown and stopping at different distances
Bluetooth control	Verify wireless command response
Overall performance	Evaluate the integrated system on a test track
15. Applications
- Industrial automation
- Warehouse transportation
- Automated guided vehicles
- Material handling systems
- Educational robotics
- Autonomous navigation
- Smart transportation systems
16. Expected Outcomes
- Accurate and smooth line following.
- Reduced zigzag movement.
- Improved steering stability.
- Automatic speed adjustment.
- Improved curve handling.
- Obstacle detection and safe stopping.
- Wireless speed and direction control.
- Flexible automatic and manual operation.
17. Future Scope
- Automatic PID parameter tuning.
- Self-learning track optimization.
- Battery level monitoring.
- Real-time OLED display.
- Junction detection and route selection.
- Improved autonomous navigation.
- Wireless performance monitoring.
18. Team Members
S.No.	Name	Roll Number
1	Paridhi	2510040024
2	Sanvitha	2510040025
3	Vanshika	2510040034
4	Soujanya	2510040047
5	Shreeneeka	2510040105
University: KL University
19. Conclusion
This project combines PID-based steering, IR reflectance sensing, adaptive speed control, encoder feedback, obstacle detection and Bluetooth communication to develop a versatile line-following robot.

The proposed system aims to improve navigation accuracy, movement stability, safety and flexibility compared to conventional line-following robots while supporting both autonomous and manual operation.
20. Software Simulation
ESP32 PID Line-Following Robot – Wokwi Simulation
The control algorithm has been implemented in Wokwi using an ESP32 development board and Embedded C/C++.

Live simulation: PID Line Following Robot
Simulation Components
Component	Simulation purpose
ESP32	Executes the control algorithm
8 slide switches	Represent primary IR sensor readings
4 slide switches	Represent predictive IR sensor readings
2 LEDs with resistors	Indicate left and right motor PWM outputs
2 clock generators	Provide simulated wheel encoder pulses
HC-SR04 ultrasonic sensor	Provides obstacle distance input
Serial Monitor	Displays sensor values, PID correction, PWM commands and RPM
Implementation Status
Feature	Status
Line position and error calculation	Implemented; serial output observed
PID steering and PWM control	Implemented; PWM commands observed
Adaptive speed control	Implemented; full scenario testing pending
Encoder pulse counting and RPM calculation	Implemented; simulated readings observed
Wheel speed feedback correction	Implemented; physical closed-loop validation pending
Predictive curve detection	Implemented; curve scenarios require validation
Obstacle detection and stopping	Implemented; complete distance testing pending
Manual control	Serial-command logic added; command testing pending
Bluetooth remote control	Planned; wireless communication not validated
Physical robot assembly and track testing	Pending
Simulation Limitations
The switches represent digital IR sensor states rather than actual reflected light. LEDs represent motor PWM outputs rather than physical motors. Independent clock generators emulate encoder pulses but do not respond to motor commands, so actual closed-loop speed regulation and robot movement have not been validated. The current obstacle logic stops the motor outputs at 20 cm or below, or on a sensor timeout; gradual slowdown remains a proposed improvement. Bluetooth communication and real-world PID tuning require further testing.
