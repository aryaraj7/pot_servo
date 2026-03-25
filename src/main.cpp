#include <Arduino.h>
#include <ESP32Servo.h>

#define POT_PIN    34
#define SERVO_PIN  13

#define NUM_ZONES  10

Servo servo;

// 10 zones: pot 0-4095 maps to 0-180 in steps of 18
const int angles[] = {0, 18, 36, 54, 72, 90, 108, 126, 144, 162, 180};

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  servo.attach(SERVO_PIN, 500, 2400);
  servo.write(0);
}

void loop() {
  int potValue = analogRead(POT_PIN);

  int zone = map(potValue, 0, 4095, 0, NUM_ZONES);
  zone = constrain(zone, 0, NUM_ZONES);
  int angle = angles[zone];

  servo.write(angle);
  Serial.printf("Pot: %d  Zone: %d  Angle: %d\n", potValue, zone, angle);
}
