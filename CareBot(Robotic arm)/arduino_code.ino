#include <Servo.h>
#include <SoftwareSerial.h>

SoftwareSerial BT(10, 11); // RX, TX (Arduino side)

const int NUM_SERVOS = 4;
//                           up-down, left-right, fwd-back, clamp
const int pins[NUM_SERVOS]   = {3, 5, 6, 9};
const int minPos[NUM_SERVOS] = {50, 0, 40, 0};
const int maxPos[NUM_SERVOS] = {150, 180, 120, 35};
int pos[NUM_SERVOS]          = {100, 0, 80, 0};

Servo servos[NUM_SERVOS];

int activeServo = -1;
int activeDir = 0;
unsigned long lastStep = 0;

const unsigned long STEP_MS = 15;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  for (int i = 0; i < NUM_SERVOS; i++) {
    servos[i].attach(pins[i]);
    servos[i].write(pos[i]);
    delay(300);
  }

  // Startup self-test: each servo nudges 5 degrees and returns
  for (int i = 0; i < NUM_SERVOS; i++) {
    servos[i].write(pos[i] + 5);
    delay(300);
    servos[i].write(pos[i]);
    delay(300);
  }
  Serial.println("Ready");
}

void loop() {
  while (BT.available() > 0) {
    char c = BT.read();
    Serial.print("Got: ");
    Serial.println(c);
    switch (c) {
      case 'A': activeServo = 0; activeDir = +1; break;
      case 'B': activeServo = 0; activeDir = -1; break;
      case 'C': activeServo = 1; activeDir = +1; break;
      case 'D': activeServo = 1; activeDir = -1; break;
      case 'G': activeServo = 2; activeDir = +1; break;
      case 'J': activeServo = 2; activeDir = -1; break;
      case 'F': activeServo = 3; activeDir = +1; break;
      case 'I': activeServo = 3; activeDir = -1; break;
      case '\n':
      case '\r':
      case ' ':
        break;
      default:
        activeServo = -1; activeDir = 0; break;
    }
  }

  if (activeServo >= 0 && millis() - lastStep >= STEP_MS) {
    lastStep = millis();
    pos[activeServo] = constrain(pos[activeServo] + activeDir,
                                 minPos[activeServo], maxPos[activeServo]);
    servos[activeServo].write(pos[activeServo]);
  }
}void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
