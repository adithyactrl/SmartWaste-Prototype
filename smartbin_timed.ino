#include <Servo.h>

// HC-SR04 pins
const byte TRIG_PIN = 7;
const byte ECHO_PIN = 6;

// Servo and status LEDs
const byte SERVO_PIN = 9;
const byte RED_LED = 5;    // Moved from D1 to avoid the Uno UART TX pin
const byte GREEN_LED = 2;

// Behaviour settings
const int OPEN_DISTANCE_CM = 20;
const unsigned long HOLD_OPEN_MS = 10000UL;
const unsigned long ECHO_TIMEOUT_US = 25000UL;

Servo lidServo;

bool lidIsOpen = false;
bool detectionHasOccurred = false;
unsigned long lastDetectionMs = 0;

int readDistanceCm()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  const unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    return -1; // No echo received within the timeout
  }

  return static_cast<int>((duration * 0.0343f) / 2.0f);
}

void setLidState(bool shouldOpen)
{
  if (shouldOpen == lidIsOpen) {
    return; // Avoid repeatedly commanding the servo
  }

  lidIsOpen = shouldOpen;

  if (lidIsOpen) {
    lidServo.write(90);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  } else {
    lidServo.write(0);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
  }
}

void setup()
{
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(0);

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
}

void loop()
{
  const int distanceCm = readDistanceCm();
  const unsigned long now = millis();

  const bool objectDetected =
      distanceCm > 0 && distanceCm < OPEN_DISTANCE_CM;

  if (objectDetected) {
    lastDetectionMs = now;
    detectionHasOccurred = true;
  }

  const bool withinHoldPeriod =
      detectionHasOccurred && (now - lastDetectionMs < HOLD_OPEN_MS);

  // Keep the lid open while an object is detected and for 10 seconds
  // after the most recent detection.
  setLidState(objectDetected || withinHoldPeriod);
}
