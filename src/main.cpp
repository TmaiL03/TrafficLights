#include <Arduino.h>

#define PIN_RED_LIGHT D3
#define PIN_YELLOW_LIGHT D2
#define PIN_GREEN_LIGHT D1

#define PIN_PIR D5

void setup() {

  // Configuring LED pins.
  pinMode(PIN_RED_LIGHT, OUTPUT);
  pinMode(PIN_YELLOW_LIGHT, OUTPUT);
  pinMode(PIN_GREEN_LIGHT, OUTPUT);

  // Configuring PIR motion sensor pin.
  pinMode(PIN_PIR, INPUT);

}

void loop() {

  digitalWrite(PIN_RED_LIGHT, HIGH);
  digitalWrite(PIN_YELLOW_LIGHT, LOW);
  digitalWrite(PIN_GREEN_LIGHT, LOW);
  delay(500);

  digitalWrite(PIN_RED_LIGHT, LOW);
  digitalWrite(PIN_YELLOW_LIGHT, HIGH);
  digitalWrite(PIN_GREEN_LIGHT, LOW);
  delay(500);

  digitalWrite(PIN_RED_LIGHT, LOW);
  digitalWrite(PIN_YELLOW_LIGHT, LOW);
  digitalWrite(PIN_GREEN_LIGHT, HIGH);
  delay(500);

}