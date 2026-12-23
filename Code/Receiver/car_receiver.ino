// Movexa - Wheelchair Receiver
// Arduino Uno + HC-05 + L298N
//
// HC-05: TXD->RX(D0), RXD->TX(D1) through a voltage divider,
//        VCC->5V, GND->GND
// L298N: ENA->D5, IN1->D2, IN2->D4, IN3->D7, IN4->D8, ENB->D6
// Disconnect the HC-05 RX/TX wires while uploading the sketch.

#define bt Serial

const byte ENA = 5, IN1 = 2, IN2 = 4;  // Left motors
const byte IN3 = 7, IN4 = 8, ENB = 6;  // Right motors

const int DRIVE_SPEED = 200;   // 0 to 255
const int TURN_SPEED  = 180;

const unsigned long MIN_GAP = 40;
const unsigned long REPLY_WAIT = 200;
const unsigned long SAFETY_TIMEOUT = 400;

char requestId = 'a';
char replyId = 0;
bool answered = false;
unsigned long requestTime = 0;
unsigned long lastValidTime = 0;

void setMotor(byte en, byte a, byte b, int speed) {
  digitalWrite(a, speed > 0 ? HIGH : LOW);
  digitalWrite(b, speed < 0 ? HIGH : LOW);
  analogWrite(en, abs(speed));
}

void drive(int left, int right) {
  setMotor(ENA, IN1, IN2, left);
  setMotor(ENB, IN3, IN4, -right);  // Reverse right-side direction
}

void execute(char cmd) {
  switch (cmd) {
    case 'F': drive( DRIVE_SPEED,  DRIVE_SPEED); break;
    case 'B': drive(-DRIVE_SPEED, -DRIVE_SPEED); break;
    case 'R': drive(-TURN_SPEED,   TURN_SPEED);  break;
    case 'L': drive( TURN_SPEED,  -TURN_SPEED);  break;
    default:  drive(0, 0);                       break;
  }
}

void sendRequest() {
  requestId = (requestId == 'z') ? 'a' : requestId + 1;
  replyId = 0;
  answered = false;
  requestTime = millis();
  bt.write(requestId);
}

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  drive(0, 0);
  bt.begin(38400);
  sendRequest();
}

void loop() {
  while (bt.available()) {
    char c = bt.read();
    if (c >= 'a' && c <= 'z') {
      replyId = c;
    } else {
      // Execute only a reply matching the current request ID.
      if (replyId == requestId && !answered) {
        execute(c);
        answered = true;
        lastValidTime = millis();
      }
      replyId = 0;
    }
  }

  unsigned long waited = millis() - requestTime;
  if ((answered && waited >= MIN_GAP) || waited >= REPLY_WAIT) {
    sendRequest();
  }

  if (millis() - lastValidTime > SAFETY_TIMEOUT) {
    drive(0, 0);
  }
}
