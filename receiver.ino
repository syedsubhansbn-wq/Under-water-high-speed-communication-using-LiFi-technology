/*
 * receiver.ino
 *
 * System 2 (Rx) — assumed on the surface/ground.
 * Receives the IR (Sony protocol) signal sent by the transmitter, decodes
 * the distance value, and displays it on a 16x2 I2C LCD.
 *
 * Part of: "Under Water High Speed Communication Using LiFi Technology"
 * JNN College of Engineering, Shimoga — Dec 2024
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <IRremote.h>

int RECV_PIN = 11;

LiquidCrystal_I2C lcd(0x27, 16, 2);

// The Sony IR protocol sends the LSB first; this reverses the 12-bit
// payload back into the original distance value sent by the transmitter.
unsigned int reverse12Bit(unsigned int num) {
  unsigned int reversed = 0;
  for (int i = 0; i < 12; i++) {
    unsigned int bit = num & 1;          // extract LSB of num
    reversed |= (bit << (11 - i));       // place it at the mirrored position
    num >>= 1;                           // shift to process the next bit
  }
  return reversed;
}

void setup() {
  IrReceiver.begin(RECV_PIN);
  Serial.begin(9600);
  Serial.println("IR Receiver Initialized (Expecting Sony Protocol)");

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Hello");
}

void loop() {
  if (IrReceiver.decode()) {
    unsigned int num = IrReceiver.decodedIRData.decodedRawData;
    unsigned int distance = reverse12Bit(num);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Object Detected");

    lcd.setCursor(0, 1);
    lcd.print("Object at :");
    lcd.setCursor(11, 1);
    lcd.print(distance);
    lcd.setCursor(14, 1);
    lcd.print("cm");

    Serial.println(distance);

    IrReceiver.resume();
  }
}
