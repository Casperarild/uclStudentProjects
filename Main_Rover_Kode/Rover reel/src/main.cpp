#include <Arduino.h>
#include <Wire.h>
#include <motorstyring.h>
#include <sensor.h>
// #include <VL53L0X.h>
// VL53L0X sensor;
#define LED 2
//#include <led_trick.h>
void setup() {
  initMotors(rightWheels);
  initMotors(leftWheels);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Wire.begin();

  sensor.setTimeout(500);
  if (!sensor.init())
  {
    Serial.println("Failed to detect and initialize sensor!");
    while (1) {}
  }
  sensor.startContinuous();
    if (sensor.timeoutOccurred()) { Serial.print(" TIMEOUT"); }
    
    return;

}

void loop() {
   Serial.print(sensor.readRangeContinuousMillimeters());
   Serial.println();
  // fremad();
  // delay(1000);
  sensordrej();
  // hoejre();
  // delay(1000);
  // venstre();
  // delay(1000);
  // bak();
  // delay(1000);
}