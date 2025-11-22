#include <esp_now.h>
#include <WiFi.h>
#include <servo.h>
#include <iostream>

// Structure example to receive data
// Must match the sender structure

int state = 0;

typedef struct struct_message {
  int a = 450;
  int b = 450;
  bool c = true;
  int d = 450;
  int e = 450;
  bool f = true;
  bool g = true;
  bool h = true;
} struct_message;

// Create a struct_message called myData
struct_message myData;

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Bytes received: ");
  Serial.println(len);
  Serial.print("JoyLeftX: ");
  Serial.println(myData.a);
  Serial.print("JoyLeftY: ");
  Serial.println(myData.b);
  Serial.print("KnapLeft: ");
  Serial.println(myData.c);
  Serial.print("JoyRightX: ");
  Serial.println(myData.d);
  Serial.print("JoyRightY: ");
  Serial.println(myData.e);
  Serial.print("KnapRight: ");
  Serial.println(myData.f);
  Serial.print("SW1: ");  //Højre knap
  Serial.println(myData.g);
  Serial.print("SW2: ");  //Venstre knap
  Serial.println(myData.h);
  Serial.println();
}
 
void startReciever() {
  // Initialize Serial Monitor
  Serial.begin(9600);
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);
  ServoPosMove = 110;
  ServoPosTurn = 90;
  ServoPosHeight = 120;
  ServoPosGrabber = 90;

  
  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
}
 
void armMovement() {
  if (myData.b < 100 & ServoPosTurn < 170) {
    ServoPosTurn++;
  }
  else if (myData.b > 900 & ServoPosTurn > 10) {
    ServoPosTurn--;
  }
  else if (myData.c == 0 & ServoPosTurn > 90) {
    ServoPosTurn--;
  }
  else if (myData.c == 0 & ServoPosTurn < 90) {
    ServoPosTurn++;
  }


 if (myData.a > 900 & ServoPosMove < 155) {
    ServoPosMove++;
  }
  else if (myData.a < 100 & ServoPosMove > 90) {
    ServoPosMove--;
  }
  else if (myData.c == 0 & ServoPosMove > 110) {
    ServoPosMove--;
  }
  else if (myData.c == 0 & ServoPosMove < 110) {
    ServoPosMove++;
  }


  if (myData.d > 900 & ServoPosHeight < 170) {
    ServoPosHeight++;
  }
  else if (myData.d < 100 & ServoPosHeight > 120) {
    ServoPosHeight--;
  }
  else if (myData.c == 0 & ServoPosHeight > 120) {
    ServoPosHeight--;
  }
  else if (myData.c == 0 & ServoPosHeight < 120) {
    ServoPosHeight++;
  }


  if (myData.e > 900 & ServoPosGrabber < 120) {
    ServoPosGrabber++;
  }
  else if (myData.e < 100 & ServoPosGrabber > 40) {
    ServoPosGrabber--;
  }
  else if (myData.c == 0 & ServoPosGrabber > 90) {
    ServoPosGrabber--;
  }
  else if (myData.c == 0 & ServoPosGrabber < 90) {
    ServoPosGrabber++;
  }

// servo_move.write(ServoPosMove);
// servo_turn.write(ServoPosTurn);
// servo_height.write(ServoPosHeight);
// servo_grabber.write(ServoPosGrabber);

ledcWrite(ServoChannel1, mapDegreesToBits(ServoPosTurn));
ledcWrite(ServoChannel2, mapDegreesToBits(ServoPosHeight));
ledcWrite(ServoChannel3, mapDegreesToBits(ServoPosMove));
ledcWrite(ServoChannel4, mapDegreesToBits(ServoPosGrabber));



delay(20);
}


int buttonState(){
if (myData.g == false){
  if(myData.h == false){
      state = 3;
      delay(400);
      return state;
    }
  }
else if (myData.h == false){
    state++;
    state = (state % 2);
    delay(400);
    return state;
  }
return state;
}



// #include <Arduino.h>
#include <VL53L0X.h>
VL53L0X sensor;
// #define motorHF_1 4
// #define motorHF_2 15
// #define motorVF_1 5
// #define motorVF_2 18
// #define motorHB_1 12
// #define motorHB_2 13
// #define motorVB_1 25
// #define motorVB_2 26
// #define LED 2
// int fart[4] = {100,150,200,250};
// int afstandV;
// int afstandH;

// void startup() {
//   pinMode(motorHF_1, OUTPUT);
//   pinMode(motorHF_2, OUTPUT);
//   pinMode(motorVF_1, OUTPUT);
//   pinMode(motorVF_2, OUTPUT);
//   pinMode(motorHB_1, OUTPUT);
//   pinMode(motorHB_2, OUTPUT);
//   pinMode(motorVB_1, OUTPUT);
//   pinMode(motorVB_2, OUTPUT);
//   pinMode(LED, OUTPUT);
// }

// void fuldfart() {
// analogWrite(motorHF_1, fart[3]);
// analogWrite(motorVF_1, fart[3]);
// analogWrite(motorHF_2, 0);
// analogWrite(motorVF_2, 0);
// analogWrite(motorHB_1, fart[3]);
// analogWrite(motorVB_1, fart[3]);
// analogWrite(motorHB_2, 0);
// analogWrite(motorVB_2, 0);
// }
// void hoejre(){
// analogWrite(motorHF_1, fart[3]);
// analogWrite(motorVF_1, 0);
// analogWrite(motorHF_2, 0);
// analogWrite(motorVF_2, fart[0]);
// analogWrite(motorHB_1, fart[3]);
// analogWrite(motorVB_1, fart[3]);
// analogWrite(motorHB_2, 0);
// analogWrite(motorVB_2, 0);
// }

// void venstre() {
// analogWrite(motorHF_1, 0);
// analogWrite(motorVF_1, fart[3]);
// analogWrite(motorHF_2, fart[0]);
// analogWrite(motorVF_2, 0);
// analogWrite(motorHB_1, fart[3]);
// analogWrite(motorVB_1, fart[3]);
// analogWrite(motorHB_2, 0);
// analogWrite(motorVB_2, 0);
// }

// void bak() {

// }

// void skarphoejre() {

// }

// void skarpvenstre() {
// }

// void fremad() {
//     if (afstandH > afstandV){
//         hoejre();
//     } 
//     else if (afstandV > afstandH){
//         venstre();
//     }
//     else {
//         fuldfart();
//     }
// }


long x = 0;

struct hbridge
{
    const int motorPinA1;
    const int motorPinA2;
    const int motorPinB1;
    const int motorPinB2;
};

struct direction 
{ 
    long A1Val;
    long A2Val;
    long B1Val;
    long B2Val;
};

void printMotorPins(hbridge motorPins) 
{
    std::cout << motorPins.motorPinA1 << std::endl;
    std::cout << motorPins.motorPinA2 << std::endl;
    std::cout << motorPins.motorPinB1 << std::endl;
    std::cout << motorPins.motorPinB2 << std::endl;
};

void initMotors (hbridge motorPins)
{
    pinMode(motorPins.motorPinA1, OUTPUT);
    pinMode(motorPins.motorPinA2, OUTPUT);
    pinMode(motorPins.motorPinB1, OUTPUT);
    pinMode(motorPins.motorPinB2, OUTPUT);
};

void steering (hbridge motorPins, direction pinValues)
{
    analogWrite(motorPins.motorPinA1, pinValues.A1Val);
    analogWrite(motorPins.motorPinA2, pinValues.A2Val);
    analogWrite(motorPins.motorPinB1, pinValues.B1Val);
    analogWrite(motorPins.motorPinB2, pinValues.B2Val);
};




hbridge leftWheels = {26, 25, 33, 32};
hbridge rightWheels = {18, 5, 4, 15};


// direction forward = {1, 0, 1, 0};
// direction reverse = {0, 1, 0, 1};
// direction stop = {0, 0, 0, 0};


// void fremad() {
//     steering(leftWheels, forward);
//     steering (rightWheels, forward);
// }

// void bak(){
//     steering(leftWheels, reverse);
//     steering(rightWheels, reverse);
// }

// void hoejre(){
//     steering(leftWheels, forward);
//     steering(rightWheels,reverse);
// }

// void venstre(){
//     steering(leftWheels, reverse);
//     steering(rightWheels, forward);
// }

// void neutral(){
//     steering(leftWheels, stop);
//     steering(rightWheels, stop);
// }


//deadzone 

void joyMotorStop(){
  direction stop = {0, 0, 0, 0}; 
        steering(leftWheels, stop);
        steering(rightWheels, stop);
        delay(200);
}


void joyFBControl(){
    if ( myData.a > 500) { //Hvis venstre joystick bliver presset op af y-aksen
        long speed = map(myData.a, 500, 1023, 50, 255);
        direction forward = {speed, 0, speed, 0};
        steering(leftWheels, forward);
        steering(rightWheels, forward);
        delay(20);

    }
    else if (myData.a < 480){ //Hvis venstre joystick bliver presset ned af y-aksen
        long speed = map(myData.a, 490, 0, 50, 255 );
        direction reverse = {0, speed, 0, speed};
        steering(leftWheels, reverse);
        steering(rightWheels, reverse);
        delay(20);
    }
}



void joyDirControl(){
    if (myData.e > 520){
        long speed = map(myData.e, 500, 1023, 80, 120);
        direction forward = {speed, 0, speed, 0};
        direction reverse = {0, speed, 0, speed}; 
        steering(leftWheels, forward);
        steering(rightWheels, reverse);
        delay(20); 
    }
    else if (myData.e < 400){
        long speed = map(myData.e, 490, 0, 80, 120);
        direction forward = {speed, 0, speed, 0};
        direction reverse = {0, speed, 0, speed};
        steering(leftWheels, reverse);
        steering(rightWheels, forward);
        delay(20);
    }
}



void joystickControl(){
  if (myData.a < 520 && myData.a > 400){  
    if (myData.e >=520 || myData.e <=400){
      joyDirControl();
    }
    else {
      joyMotorStop();
    } 
  }
  else if (myData.a >= 520 || myData.a <= 400 ){ //Eller hvis venstre joystick bliver presset op eller ned
      joyFBControl();                            //Kør joyFBControl
  }  
} 



/*
int main() 
{
    printMotorPins(leftWheels);
    std::cout << "---" << std::endl;
    printMotorPins(rightWheels);
    std::cout << "---" << std::endl;
    steering(leftWheels, forward);
}
*/

direction forwardL = {255, 0, 255, 0};
direction forwardR = {255, 0, 255, 0};
direction slowR = {125, 0, 125, 0};
direction stop = {0, 0, 0, 0}; 
// Define distance thresholds
const int minDistance = 450;
const int maxDistance = 500;

// Define maximum motor speed
const int motorSpeedMax = 200;

void sensorstyr() {
  direction reverse = {0, 255, 0, 255};
  int distance1 = sensor1.readRangeSingleMillimeters();
  int distance2 = sensor2.readRangeSingleMillimeters();
  
  int motorSpeed1 = map(distance1, minDistance, maxDistance, 0, motorSpeedMax);
  int motorSpeed2 = map(distance2, minDistance, maxDistance, 0, motorSpeedMax);
  motorSpeed1 = constrain(motorSpeed1, 0, motorSpeedMax);
  motorSpeed2 = constrain(motorSpeed2, 0, motorSpeedMax);

  Serial.print("Distance Left: ");
  Serial.print(distance1);
  Serial.print(", Motor Speed 1: ");
  Serial.println(motorSpeed1);
  Serial.print("Distance Right: ");
  Serial.print(distance2);
  Serial.print(", Motor Speed 2: ");
  Serial.println(motorSpeed2);

  // Adjust both wheels based on sensor readings
  forwardL.A1Val = forwardL.B1Val = motorSpeed2;
  forwardR.A1Val = forwardR.B1Val = motorSpeed1;

// if(distance1 < minDistance){
//   steering(leftWheels, stop);
//   steering(rightWheels,stop);
//   delay(100);

//   steering(leftWheels, forwardL);
//   steering(rightWheels, reverse);
//   delay(100);

//   steering(leftWheels, stop);
//   steering(rightWheels,stop);
//   delay(100);
// }

  steering(leftWheels, forwardL);
  steering(rightWheels, forwardR);

  if (motorSpeed1 < motorSpeed2) {
    Serial.println("Turning left");
  } else if (motorSpeed2 < motorSpeed1) {
    Serial.println("Turning right");
  } else {
    Serial.println("Going straight");
  }
}










// void speedJoyControl(){
//     if ( myData.a >= 850){ //Venstre Joystick fuld 3/3 frem, pwm 255
//         direction forward = {255, 0, 255, 0};
//         fremad();
//     }
//     else if (myData.a >= 680 && myData.a <850){ //Venstre Joystick 2/3 frem, pwm 200
//         direction forward = {200, 0, 200, 0};
//         fremad();
//     }
//     else if (myData.a >512 && myData.a < 680){ //Venstre Joystick 1/3 frem, pwm 130 
//         direction forward = {130, 0, 130, 0};
//         fremad();
//     }
//     else if (myData.a == 512){ //Venstre Joystick neutral
//         direction stop = {0, 0, 0, 0};
//         neutral();
//     }
//     else if (myData.a < 512 && myData.a >= 341 ){ //Venstre Joystick 1/3 tilbage, pwm 130
//         direction reverse = {0, 130, 0, 130};
//         bak()
//     }
//     else if ( myData.a < 341 && myData.a > 171){ //Venstre Joystick 2/3 tilbage, pwm 200
//         direction reverse = {0, 200, 0, 200};
//         bak()
//     }
//     else if ( myData.a <= 171){ //Venstre Joystick fuld 3/3 tilbage, pwm 255
//         direction reverse = {0, 255, 0, 255};
//         bak()
//     } 
// }

// void directionJoyConrol(){
//     if ( myData.d >= 850){ //Højre Joystick fuld 3/3 til venstre, pwm 255
//         direction forward = {1, 0, 1, 0};
//         direction reverse = {0, 1, 0, 1};
//         venstre();
//     }
//     else if (myData.d >= 680 && myData.d <850){ //Højre Joystick 2/3 til venstre, pwm 200
//         direction forward = {1, 0, 1, 0};
//         direction reverse = {0, 1, 0, 1};
//         venstre();
//     }
//     else if (myData.d >512 && myData.d < 680){ //Højre Joystick 1/3 til venstre, pwm 125 
//         direction forward = {1, 0, 1, 0};
//         direction reverse = {0, 1, 0, 1};
//         venstre();
//     }
//     else if (myData.d == 512){ //Højre Joystick neutral
//         direction forward = {0, 0, 0, 0};
//         direction reverse = {0, 0, 0, 0};
//         neutral();
//     }
//     else if (myData.d < 512 && myData.d >= 341 ){ //Højre Joystick 1/3 til højre, pwm 125
//         direction forward = {125, 0, 125, 0};
//         direction reverse = {0, 125, 0, 125};
//         hoejre();
//     }
//     else if ( myData.d < 341 && myData.d > 171){ //Højre Joystick 2/3 til højre, pwm 200
//         direction forward = {200, 0, 200, 0};
//         direction reverse = {0, 200, 0, 200};
//         hoejre();
//     }
//     else if ( myData.d <= 171) { //Højre Joystick fuld 3/3 til højre, pwm 255
//         direction forward = {255, 0, 255, 0};
//         direction reverse = {0, 255, 0, 255};
//         hoejre();
//     }
// }
