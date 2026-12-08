#include <Arduino.h>
// Adjustable movement settings
const int MIN_ANGLE = 25;
const int MAX_ANGLE = 85;

const unsigned long CLOSE_TIME = 900;
const unsigned long CLOSED_PAUSE = 300;
const unsigned long OPEN_TIME = 900;
const unsigned long OPEN_PAUSE = 600;

const unsigned long CYCLE_TIME =
  CLOSE_TIME + CLOSED_PAUSE +
  OPEN_TIME + OPEN_PAUSE;

// Smooth transition function
float smoothStep(float t) {
  return t * t * (3.0 - 2.0 * t);
}

// Calculate the wing angle
int getWingAngle(unsigned long elapsed) {

  unsigned long position = elapsed % CYCLE_TIME;

  if (position < CLOSE_TIME) {
    float t = (float)position / CLOSE_TIME;
    float smooth = smoothStep(t);

    return MAX_ANGLE -
      (MAX_ANGLE - MIN_ANGLE) * smooth;
  }

  position -= CLOSE_TIME;

  if (position < CLOSED_PAUSE) {
    return MIN_ANGLE;
  }

  position -= CLOSED_PAUSE;

  if (position < OPEN_TIME) {
    float t = (float)position / OPEN_TIME;
    float smooth = smoothStep(t);

    return MIN_ANGLE +
      (MAX_ANGLE - MIN_ANGLE) * smooth;
  }

  return MAX_ANGLE;
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  int angle = getWingAngle(millis());

  Serial.println(angle);

  delay(50);
}

