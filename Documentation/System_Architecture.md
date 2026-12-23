# System Architecture

## Data Flow

1. The Arduino Uno receiver sends a lowercase request identifier (`a` through `z`) over its HC-05 serial link.
2. The Arduino Nano transmitter receives the request.
3. The Nano reads six accelerometer bytes from the MPU6050 and calculates Pitch and Roll.
4. The Nano compares the angles against the calibrated neutral position and gesture thresholds.
5. The Nano replies with the same request identifier followed by one command character (`F`, `B`, `L`, `R`, or `S`).
6. The Uno checks that the response identifier matches its current request and, if valid, executes the movement command through the L298N.

## Transmitter Settings

| Setting | Value |
|---|---:|
| Bluetooth serial baud rate | 38400 |
| MPU6050 I2C address | 0x68 |
| Start angle | 25 degrees |
| Stop angle | 15 degrees |
| Calibration samples | 100 |
| Sensor I2C timeout | 3000 microseconds |

## Receiver Settings

| Setting | Value |
|---|---:|
| Bluetooth serial baud rate | 38400 |
| Drive PWM | 200 / 255 |
| Turn PWM | 180 / 255 |
| Minimum request gap | 40 ms |
| Reply wait limit | 200 ms |
| Safety timeout | 400 ms |

## Scope and Limitations

This document describes the supplied code, not independent test results. Bluetooth Master/Slave configuration, power-system details, exact motor specifications, and physical emergency-stop implementation are not established by the sketches. Verify these items on the actual prototype and document the tested configuration.
