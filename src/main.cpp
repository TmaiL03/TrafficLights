#include <Arduino.h>

// LED pin assignments.
#define PIN_RED_LIGHT D3
#define PIN_YELLOW_LIGHT D2
#define PIN_GREEN_LIGHT D1

// Motion sensor pin assignment.
#define PIN_PIR D5

#define MOTION_INACTIVITY_THRESHOLD 3000
#define YELLOW_HOLD_DURATION 3000

enum LIGHT_STATE {
  RED,
  YELLOW,
  GREEN
};

volatile bool motionDetected = false;
LIGHT_STATE currentLight = RED;
long greenStart = millis();

void IRAM_ATTR isr() {
  // Guard preventing immediate pivots from yellow to green state (unrealistic).
  if(currentLight != YELLOW) {
    motionDetected = true;
  }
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

  // If motion detected, check for red, and set to green if motion detected.
  if(motionDetected) {

    Serial.println("[INFO] Motion has been detected by the sensor.");

    // If current light is red, set to green and start inactivity timer.
    if(currentLight == RED) {
      Serial.println("[GREEN] Object may proceed.");
      setLightState(GREEN);
      greenStart = millis();
    }
    
    motionDetected = false;

  // If no motion detected while green, check inactivity time.
  } else if (!motionDetected && currentLight == GREEN) {

    long greenDuration = millis() - greenStart;

    // If no motion detected for threshold-specified duraction, enact stop light procedure.
    if(greenDuration >= MOTION_INACTIVITY_THRESHOLD) {

      Serial.println("[YELLOW] Inactivity time (" + String(MOTION_INACTIVITY_THRESHOLD) + "ms) exceeded. Proceed with caution during transition to red.");
      setLightState(YELLOW);

      long yellowStart = millis();
      long yellowDuration = 0;

      // Compute yellow duration until held duration surpassed.
      do {
        yellowDuration = millis() - yellowStart;
        yield();
      } while(yellowDuration <= YELLOW_HOLD_DURATION);
      
      // Set light state to red and reset green timer.
      setLightState(RED);
      Serial.println("[RED] Object cannot proceed until motion detected.");
      greenStart = 0;

    }

  }

}