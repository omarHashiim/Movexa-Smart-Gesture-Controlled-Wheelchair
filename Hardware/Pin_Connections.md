# Pin Connections

## Transmitter – Arduino Nano

### MPU6050

| MPU6050 | Arduino Nano |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

### HC-05

| HC-05 | Arduino Nano |
|---|---|
| TXD | RX / D0 |
| RXD | TX / D1 through a voltage divider |
| VCC | 5V |
| GND | GND |

## Receiver – Arduino Uno

### HC-05

| HC-05 | Arduino Uno |
|---|---|
| TXD | RX / D0 |
| RXD | TX / D1 through a voltage divider |
| VCC | 5V |
| GND | GND |

### L298N

| L298N | Arduino Uno | Function |
|---|---|---|
| ENA | D5 | Left motor PWM enable |
| IN1 | D2 | Left motor direction |
| IN2 | D4 | Left motor direction |
| IN3 | D7 | Right motor direction |
| IN4 | D8 | Right motor direction |
| ENB | D6 | Right motor PWM enable |

**Upload note:** Both sketches use hardware serial pins D0/D1 for the HC-05. Disconnect the HC-05 RX/TX wires while uploading the sketch, then reconnect them.

**Electrical note:** The HC-05 RX input is a 3.3V logic input on common modules; use an appropriate voltage divider or level shifter from the Arduino TX line. Confirm the exact breakout-board requirements before wiring. Ensure all required grounds are common. Verify motor-driver and motor power requirements independently; do not power motors from the Arduino 5V pin.
