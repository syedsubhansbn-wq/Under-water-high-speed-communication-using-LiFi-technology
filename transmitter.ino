/*
 * transmitter.ino
 *
 * System 1 (Tx) — assumed underwater.
 * Reads distance from an ultrasonic sensor and transmits it via an IR LED
 * using the Sony IR protocol (12 bits), acting as the "LiFi" data link.
 *
 * Part of: "Under Water High Speed Communication Using LiFi Technology"
 * JNN College of Engineering, Shimoga — Dec 2024
 */

#include <IRremote.hpp>

const int trig_Pin   = 5;
const int echo_Pin   = 6;
const int IR_LED_PIN = 3;   // Pin connected to IR LED

IRsend irsend;

void setup() {
  Serial.begin(9600);
  irsend.begin(IR_LED_PIN);  // Initialize IR transmitter
  Serial.println("IR Sender Ready");

  pinMode(trig_Pin, OUTPUT);
  pinMode(echo_Pin, INPUT);
}

void loop() {
  // Trigger the ultrasonic sensor
  digitalWrite(trig_Pin, LOW);
  delayMicroseconds(2);
  digitalWrite(trig_Pin, HIGH);
  delayMicroseconds(200);
  digitalWrite(trig_Pin, LOW);

  // Measure echo pulse duration and convert to distance (cm)
  long duration = pulseIn(echo_Pin, HIGH);
  int distance  = duration * 0.0343 / 2;

  if (distance < 500) {
    irsend.sendSony(distance, 12);
    Serial.println("Data sent: " + String(distance));
    delay(1000); // Wait 1 second before sending the next signal
  }
}
