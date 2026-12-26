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

volatile bool motionDetected = false;
LIGHT_STATE currentLight = RED;

void IRAM_ATTR isr() {
  motionDetected = true;
}

// Setting LED state.
void setLightState(LIGHT_STATE lightState) {

  currentLight = lightState;

  switch(lightState) {

    case RED:
      digitalWrite(PIN_RED_LIGHT, HIGH);
      digitalWrite(PIN_YELLOW_LIGHT, LOW);
      digitalWrite(PIN_GREEN_LIGHT, LOW);
      break;

    case YELLOW:
      digitalWrite(PIN_RED_LIGHT, LOW);
      digitalWrite(PIN_YELLOW_LIGHT, HIGH);
      digitalWrite(PIN_GREEN_LIGHT, LOW);
      break;

    case GREEN:
      digitalWrite(PIN_RED_LIGHT, LOW);
      digitalWrite(PIN_YELLOW_LIGHT, LOW);
      digitalWrite(PIN_GREEN_LIGHT, HIGH);
      break;
  }

}

void setup() {

  // Configuring LED pins.
  pinMode(PIN_RED_LIGHT, OUTPUT);
  pinMode(PIN_YELLOW_LIGHT, OUTPUT);
  pinMode(PIN_GREEN_LIGHT, OUTPUT);

  // Configuring PIR motion sensor pin.
  pinMode(PIN_PIR, INPUT);

  attachInterrupt(digitalPinToInterrupt(PIN_PIR), isr, RISING);

  // Set initial state.
  digitalWrite(PIN_RED_LIGHT, HIGH);
  digitalWrite(PIN_YELLOW_LIGHT, LOW);
  digitalWrite(PIN_GREEN_LIGHT, LOW);

  Serial.begin(15200);

}

void loop() {

  if(motionDetected) {

    setLightState(YELLOW);
    delay(1000);
    motionDetected = false;

  } else {

    setLightState(RED);

  }

}