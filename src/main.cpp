#include <Arduino.h>

// LED pin assignments.
#define PIN_RED_LIGHT D3
#define PIN_YELLOW_LIGHT D2
#define PIN_GREEN_LIGHT D1

// Motion sensor pin assignment.
#define PIN_PIR D5

enum LIGHT_STATE {
  RED,
  YELLOW,
  GREEN
};

bool motionDetected = false;
LIGHT_STATE currentLight = RED;

void setup() {

  // Configuring LED pins.
  pinMode(PIN_RED_LIGHT, OUTPUT);
  pinMode(PIN_YELLOW_LIGHT, OUTPUT);
  pinMode(PIN_GREEN_LIGHT, OUTPUT);

  // Configuring PIR motion sensor pin.
  pinMode(PIN_PIR, INPUT);

  // Set initial state.
  digitalWrite(PIN_RED_LIGHT, HIGH);
  digitalWrite(PIN_YELLOW_LIGHT, LOW);
  digitalWrite(PIN_GREEN_LIGHT, LOW);

}

void loop() {
  
}