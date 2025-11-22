#include <Arduino.h>
#include <Wire.h>
//#include <motorstyring.h>
#include <sensor.h>
//#include <servo.h>
#include <reciever.h>
// #include <VL53L0X.h>
// VL53L0X sensor;
#define LED 2
//#include <led_trick.h>


void setup() {
  Serial.begin(9600);
  I2Cskift();
  startsens();
  Wire.begin();
  startReciever(); //klargøring og init af wifi kommunikation. Se reciever.h for funktionalitet
  initMotors(rightWheels);
  initMotors(leftWheels);
  joyMotorStop();
  pinMode(LED, OUTPUT);
  startServoLedc();



  /*
  sensor.setTimeout(500);
  if (!sensor.init())
  {
    Serial.println("Failed to detect and initialize sensor!");
    while (1) {}
  }
  sensor.startContinuous();
    if (sensor.timeoutOccurred()) { 
      Serial.print(" TIMEOUT"); 
    }
    return;
    */
}

void loop() {
//Serial.print(sensor.readRangeContinuousMillimeters());
//Serial.println();

//Serial.print("servo state: ");
//Serial.println(ServoPosGrabber);
//Serial.println(ServoPosHeight);
//Serial.println(ServoPosMove);
//Serial.println(ServoPosTurn);

// for(int i = 102; i < 510; i++){
//   ledcWrite(ServoChannel1, i);
//   delay(10);
// }

// for(int i = 510; i > 102; i--){
//   ledcWrite(ServoChannel1, i);
//   delay(10);
// }
Serial.println(buttonState());

if (buttonState() == 0){
    joystickControl();
    digitalWrite(LED, LOW);
  } 
else if (buttonState() == 1) {
    armMovement();
    digitalWrite(LED, HIGH);
  } 
else if (buttonState() == 3) { 
    sensorstyr();
    digitalWrite(LED, LOW);
    delay(50);
  }
}