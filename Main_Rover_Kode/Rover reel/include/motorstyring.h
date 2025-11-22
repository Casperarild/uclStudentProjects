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
#include <Arduino.h>
#include <iostream>

struct hbridge
{
    const int motorPinA1;
    const int motorPinA2;
    const int motorPinB1;
    const int motorPinB2;
};

struct direction 
{ 
    bool A1Val;
    bool A2Val;
    bool B1Val;
    bool B2Val;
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
    digitalWrite(motorPins.motorPinA1, pinValues.A1Val);
    digitalWrite(motorPins.motorPinA2, pinValues.A2Val);
    digitalWrite(motorPins.motorPinB1, pinValues.B1Val);
    digitalWrite(motorPins.motorPinB2, pinValues.B2Val);
};

hbridge leftWheels = {12, 13, 26, 27};
hbridge rightWheels = {15, 4, 18, 5};

direction forward = {1, 0, 1, 0};
direction reverse = {0, 1, 0, 1};
direction stop = {0, 0, 0, 0};


void fremad() {
    steering(leftWheels, forward);
    steering (rightWheels, forward);
}
void bak(){
    steering(leftWheels, reverse);
    steering(rightWheels, reverse);
}
void hoejre(){
    steering(leftWheels, forward);
    steering(rightWheels,reverse);
}
void venstre(){
    steering(leftWheels, reverse);
    steering(rightWheels, forward);
}
int main() 
{
    printMotorPins(leftWheels);
    std::cout << "---" << std::endl;
    printMotorPins(rightWheels);
    std::cout << "---" << std::endl;
    steering(leftWheels, forward);
}
void sensordrej(){
//   if (afstand >=500 & afstand <1000)
//     //digitalWrite(LED, HIGH);
//   else 
  if (sensor.readRangeContinuousMillimeters() <50){
    steering(rightWheels, forward);
    steering(leftWheels, forward);
    }
  else if (sensor.readRangeContinuousMillimeters()>=100){
   steering(leftWheels, forward);
   steering(rightWheels, reverse);
  }
}