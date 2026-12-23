// Movexa - Gesture Transmitter
// Arduino Nano + MPU6050 + HC-05
//
// MPU6050: VCC->5V, GND->GND, SDA->A4, SCL->A5
// HC-05: TXD->RX(D0), RXD->TX(D1) through a voltage divider,
//        VCC->5V, GND->GND
// Disconnect the HC-05 RX/TX wires while uploading the sketch.

#include <Wire.h>
#include <math.h>

#define bt Serial

const byte MPU = 0x68;
const float START_ANGLE = 25.0;
const float STOP_ANGLE  = 15.0;
const int PITCH_SIGN = 1;
const int ROLL_SIGN  = 1;

float pitchOffset = 0, rollOffset = 0;
char command = 'S';

bool readAngles(float &pitch, float &roll) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU, (byte)6) != 6) return false;

  int16_t ax = Wire.read() << 8; ax |= Wire.read();
  int16_t ay = Wire.read() << 8; ay |= Wire.read();
  int16_t az = Wire.read() << 8; az |= Wire.read();
  if (ax == 0 && ay == 0 && az == 0) return false;

  pitch = atan2(-(float)ax, sqrt((float)ay * ay + (float)az * az)) * 180.0 / PI;
  roll  = atan2((float)ay, (float)az) * 180.0 / PI;
  return true;
}

void wakeSensor() {
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();
}

void calibrate() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(1500);
  float p, r, sumP = 0, sumR = 0;
  int count = 0;
  while (count < 100) {
    if (readAngles(p, r)) {
      sumP += p;
      sumR += r;
      count++;
    } else {
      digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
      wakeSensor();
      delay(200);
    }
    delay(10);
  }
  pitchOffset = sumP / count;
  rollOffset  = sumR / count;
  digitalWrite(LED_BUILTIN, LOW);
}

void updateCommand() {
  float p, r;
  if (!readAngles(p, r)) {
    command = 'S';
    wakeSensor();
    return;
  }

  p = (p - pitchOffset) * PITCH_SIGN;
  r = (r - rollOffset) * ROLL_SIGN;

  float limit = (command == 'S') ? START_ANGLE : STOP_ANGLE;

  if (fabs(p) < limit && fabs(r) < limit) command = 'S';
  else if (fabs(p) >= fabs(r))            command = (p > 0) ? 'F' : 'B';
  else                                    command = (r > 0) ? 'R' : 'L';
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  bt.begin(38400);
  Wire.begin();
  Wire.setWireTimeout(3000, true);
  wakeSensor();
  calibrate();
}

void loop() {
  // The receiver requests a fresh reading using a lowercase character.
  char request = 0;
  while (bt.available()) {
    char c = bt.read();
    if (c >= 'a' && c <= 'z') request = c;
  }

  if (request) {
    updateCommand();
    bt.write(request);
    bt.write(command);
  }
}
