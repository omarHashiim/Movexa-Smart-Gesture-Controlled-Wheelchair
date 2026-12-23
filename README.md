# Movexa – Smart Gesture-Controlled Wheelchair

**Slogan:** Innovating Mobility  
**University:** Horus University (HUE) – Faculty of Artificial Intelligence  
**Supervisor:** Dr. Ahmed Sameh

Movexa is a university robotics prototype that aims to make wheelchair movement easier to control through hand gestures. A gesture-control glove carries an MPU6050 motion sensor. An Arduino Nano reads the sensor's tilt, converts it into a movement command, and communicates wirelessly with an Arduino Uno on the wheelchair.

> **Project status:** This repository documents the prototype and the two Arduino sketches supplied by the project team. Hardware behavior and safety must be verified on the actual assembled wheelchair before use. This prototype is not a certified mobility or medical device.

## System Overview

```text
Hand gesture / glove
        |
        v
     MPU6050
        |
        v
 Arduino Nano
  (Transmitter)
        |
     HC-05
  Bluetooth link
        |
     HC-05
        |
        v
  Arduino Uno
   (Receiver)
        |
      L298N
   Motor Driver
        |
        v
     DC Motors
```

The Uno periodically requests a sensor-derived command. The Nano responds with the request identifier followed by a movement character. The Uno checks the identifier before executing the command.

## Implemented in the supplied code

- MPU6050 accelerometer readings are used to calculate Pitch and Roll.
- Startup calibration averages 100 valid angle readings to establish the neutral position.
- Gesture thresholds use `START_ANGLE = 25°` and `STOP_ANGLE = 15°`.
- Movement commands: `F` (forward), `B` (backward), `R` (right), `L` (left), and `S` (stop).
- Bluetooth request/response communication uses a changing request ID (`a` to `z`).
- The receiver controls the left and right motor sides through an L298N driver using PWM.
- The receiver stops the motors if no valid response has been received within the configured safety timeout.

## Repository Structure

```text
Movexa-Smart-Gesture-Controlled-Wheelchair/
├── Code/
│   ├── Transmitter/
│   │   └── gesture_transmitter.ino
│   └── Receiver/
│       └── car_receiver.ino
├── Hardware/
│   ├── Components.md
│   └── Pin_Connections.md
├── Documentation/
│   └── System_Architecture.md
└── README.md
```

## Hardware Components

The supplied sketches and project information identify these components:

- Arduino Nano – transmitter-side controller
- Arduino Uno – wheelchair-side receiver controller
- MPU6050 – hand tilt / motion sensor
- HC-05 Bluetooth modules – wireless serial communication
- L298N – motor driver
- DC gear motors
- Mechanical chassis, wheels, wiring, and gesture-control glove

Refer to [`Hardware/Components.md`](Hardware/Components.md) and [`Hardware/Pin_Connections.md`](Hardware/Pin_Connections.md).

## Code

- [`gesture_transmitter.ino`](Code/Transmitter/gesture_transmitter.ino): reads the MPU6050, calibrates the neutral position, determines a gesture command, and replies to receiver requests.
- [`car_receiver.ino`](Code/Receiver/car_receiver.ino): sends requests, validates replies, and controls the motor driver.

## Important Configuration Notes

- Both sketches call `Serial.begin(38400)`. The HC-05 UART configuration must be compatible with this baud rate.
- The sketches use the Arduino hardware serial pins D0 (RX) and D1 (TX) for the HC-05. Disconnect the HC-05 RX/TX wires while uploading sketches, as noted in the source comments.
- The HC-05 modules must be configured and paired in the intended Master/Slave roles. The sketches alone do not configure those Bluetooth roles.
- The receiver uses PWM values of `200` for driving and `180` for turning (range 0–255).
- The right motor side is driven with an inverted sign in `drive()` to account for the mechanical motor orientation described in the code.

## Safety and Testing

Test the electronics with the drive wheels safely raised or the motors otherwise mechanically disengaged before testing movement commands. Verify forward, backward, left, right, stop, motor polarity, Bluetooth loss behavior, and sensor failure behavior in a controlled environment. Provide an accessible physical emergency stop and suitable power protection before any human operation. Do not rely on the software timeout as the only safety mechanism.

## Team Members

- Omar Assem Hashim – Robotics
- Mohamed Atef Hafiz – Robotics
- Ahmed Gaber Abd ElAziz – Robotics
- Mohamed Osama Mansour – Intelligent Systems

## Future Improvements

These are potential improvements, not claims about features already implemented:

- Add and validate an independent physical emergency-stop circuit.
- Test communication loss, sensor disconnection, and power interruption under controlled conditions.
- Add filtering and more robust motion classification if testing shows it is needed.
- Document the verified wiring, power ratings, and mechanical specifications.
- Add project photos, circuit diagrams, and demonstration videos.

## License

No license has been added yet. Until a license is selected, the repository should be treated as having all rights reserved by its owner(s).

## 📸 Project Gallery

Here are some photos of the Movexa Smart Gesture-Controlled Wheelchair prototype.

![Movexa Project 1](Images/WhatsApp%20Image%202026-12-23%20at%2010.32.02%20PM%20%281%29.jpeg)

![Movexa Project 2](Images/WhatsApp%20Image%202026-12-23%20at%2010.32.02%20PM.jpeg)

![Movexa Project 3](Images/WhatsApp%20Image%202026-12-23%20at%2010.32.03%20PM%20%281%29.jpeg)

![Movexa Project 4](Images/WhatsApp%20Image%202026-12-23%20at%2010.32.03%20PM.jpeg)

## 🔌 Wiring Diagram

The following diagram illustrates the wheelchair's electronic connections, including the Arduino Uno, HC-05 Bluetooth module, L298N motor driver, and DC motors.

![Movexa Wiring Diagram](Images/WhatsApp%20Image%202026-12-23%20at%2011.14.55%20PM.jpeg)
