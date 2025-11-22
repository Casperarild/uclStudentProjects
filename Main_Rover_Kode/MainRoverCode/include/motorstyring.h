// // #include <Arduino.h>
// #include <VL53L0X.h>
// VL53L0X sensor;
// // #define motorHF_1 4
// // #define motorHF_2 15
// // #define motorVF_1 5
// // #define motorVF_2 18
// // #define motorHB_1 12
// // #define motorHB_2 13
// // #define motorVB_1 25
// // #define motorVB_2 26
// // #define LED 2
// // int fart[4] = {100,150,200,250};
// // int afstandV;
// // int afstandH;

// // void startup() {
// //   pinMode(motorHF_1, OUTPUT);
// //   pinMode(motorHF_2, OUTPUT);
// //   pinMode(motorVF_1, OUTPUT);
// //   pinMode(motorVF_2, OUTPUT);
// //   pinMode(motorHB_1, OUTPUT);
// //   pinMode(motorHB_2, OUTPUT);
// //   pinMode(motorVB_1, OUTPUT);
// //   pinMode(motorVB_2, OUTPUT);
// //   pinMode(LED, OUTPUT);
// // }

// // void fuldfart() {
// // analogWrite(motorHF_1, fart[3]);
// // analogWrite(motorVF_1, fart[3]);
// // analogWrite(motorHF_2, 0);
// // analogWrite(motorVF_2, 0);
// // analogWrite(motorHB_1, fart[3]);
// // analogWrite(motorVB_1, fart[3]);
// // analogWrite(motorHB_2, 0);
// // analogWrite(motorVB_2, 0);
// // }
// // void hoejre(){
// // analogWrite(motorHF_1, fart[3]);
// // analogWrite(motorVF_1, 0);
// // analogWrite(motorHF_2, 0);
// // analogWrite(motorVF_2, fart[0]);
// // analogWrite(motorHB_1, fart[3]);
// // analogWrite(motorVB_1, fart[3]);
// // analogWrite(motorHB_2, 0);
// // analogWrite(motorVB_2, 0);
// // }

// // void venstre() {
// // analogWrite(motorHF_1, 0);
// // analogWrite(motorVF_1, fart[3]);
// // analogWrite(motorHF_2, fart[0]);
// // analogWrite(motorVF_2, 0);
// // analogWrite(motorHB_1, fart[3]);
// // analogWrite(motorVB_1, fart[3]);
// // analogWrite(motorHB_2, 0);
// // analogWrite(motorVB_2, 0);
// // }

// // void bak() {

// // }

// // void skarphoejre() {

// // }

// // void skarpvenstre() {
// // }

// // void fremad() {
// //     if (afstandH > afstandV){
// //         hoejre();
// //     } 
// //     else if (afstandV > afstandH){
// //         venstre();
// //     }
// //     else {
// //         fuldfart();
// //     }
// // }
// #include <Arduino.h>
// #include <iostream>
// #include <reciever.h>

// long x = 0;

// struct hbridge
// {
//     const int motorPinA1;
//     const int motorPinA2;
//     const int motorPinB1;
//     const int motorPinB2;
// };

// struct direction 
// { 
//     long A1Val;
//     long A2Val;
//     long B1Val;
//     long B2Val;
// };

// void printMotorPins(hbridge motorPins) 
// {
//     std::cout << motorPins.motorPinA1 << std::endl;
//     std::cout << motorPins.motorPinA2 << std::endl;
//     std::cout << motorPins.motorPinB1 << std::endl;
//     std::cout << motorPins.motorPinB2 << std::endl;
// };

// void initMotors (hbridge motorPins)
// {
//     pinMode(motorPins.motorPinA1, OUTPUT);
//     pinMode(motorPins.motorPinA2, OUTPUT);
//     pinMode(motorPins.motorPinB1, OUTPUT);
//     pinMode(motorPins.motorPinB2, OUTPUT);
// };

// void steering (hbridge motorPins, direction pinValues)
// {
//     analogWrite(motorPins.motorPinA1, pinValues.A1Val);
//     analogWrite(motorPins.motorPinA2, pinValues.A2Val);
//     analogWrite(motorPins.motorPinB1, pinValues.B1Val);
//     analogWrite(motorPins.motorPinB2, pinValues.B2Val);
// };

// hbridge leftWheels = {12, 13, 26, 27};
// hbridge rightWheels = {15, 4, 18, 5};


// // direction forward = {1, 0, 1, 0};
// // direction reverse = {0, 1, 0, 1};
// // direction stop = {0, 0, 0, 0};


// // void fremad() {
// //     steering(leftWheels, forward);
// //     steering (rightWheels, forward);
// // }

// // void bak(){
// //     steering(leftWheels, reverse);
// //     steering(rightWheels, reverse);
// // }

// // void hoejre(){
// //     steering(leftWheels, forward);
// //     steering(rightWheels,reverse);
// // }

// // void venstre(){
// //     steering(leftWheels, reverse);
// //     steering(rightWheels, forward);
// // }

// // void neutral(){
// //     steering(leftWheels, stop);
// //     steering(rightWheels, stop);
// // }


// //deadzone 


// void joyFBControl(){
//     if ( myData.a > 520) {
//         long speed = map(myData.a, 520, 1023, 0, 255);
//         direction forward = {speed, 0, speed, 0};
//         steering(leftWheels, forward);
//         steering(rightWheels, forward);
//         delay(50);
//     }
//     else if (myData.a < 400){
//         long speed = map(myData.a, 400, 0, 0, 255 );
//         direction reverse = {0, speed, 0, speed};
//         steering(leftWheels, reverse);
//         steering(rightWheels, reverse);
//         delay(50);
//     }
// }


// void joyDirControl(){
//     if (myData.d > 520){
//         long speed = map(myData.d, 520, 1023, 125, 255);
//         direction forward = {speed, 0, speed, 0};
//         direction reverse = {0, speed, 0, speed}; 
//         steering(leftWheels, forward);
//         steering(rightWheels, reverse);
//         delay(50); 
//     }
//     else if (myData.d < 400){
//         long speed = map(myData.d, 400, 1023, 125, 255);
//         direction forward = {speed, 0, speed, 0};
//         direction reverse = {0, speed, 0, speed};
//         steering(leftWheels, reverse);
//         steering(rightWheels, forward);
//         delay(50);
//     }
// }


// void joystickControl(){
//     if (myData.a >= 520 || myData.a <= 400 ){
//         joyFBControl();
//     }   
//     else{
//         joyDirControl();
//     }
// }



// /*
// int main() 
// {
//     printMotorPins(leftWheels);
//     std::cout << "---" << std::endl;
//     printMotorPins(rightWheels);
//     std::cout << "---" << std::endl;
//     steering(leftWheels, forward);
// }
// */

// void sensordrej(){
//   if (sensor.readRangeContinuousMillimeters() <50){
//     direction forward = {255, 0, 255, 0};
//     steering(rightWheels, forward);
//     steering(leftWheels, forward);
//     }
//   else if (sensor.readRangeContinuousMillimeters()>=100){
//     direction forward = {255, 0, 255, 0};
//     direction reverse = {0, 255, 0, 255};
//     steering(leftWheels, forward);
//     steering(rightWheels, reverse);
//   }
// }










// // void speedJoyControl(){
// //     if ( myData.a >= 850){ //Venstre Joystick fuld 3/3 frem, pwm 255
// //         direction forward = {255, 0, 255, 0};
// //         fremad();
// //     }
// //     else if (myData.a >= 680 && myData.a <850){ //Venstre Joystick 2/3 frem, pwm 200
// //         direction forward = {200, 0, 200, 0};
// //         fremad();
// //     }
// //     else if (myData.a >512 && myData.a < 680){ //Venstre Joystick 1/3 frem, pwm 130 
// //         direction forward = {130, 0, 130, 0};
// //         fremad();
// //     }
// //     else if (myData.a == 512){ //Venstre Joystick neutral
// //         direction stop = {0, 0, 0, 0};
// //         neutral();
// //     }
// //     else if (myData.a < 512 && myData.a >= 341 ){ //Venstre Joystick 1/3 tilbage, pwm 130
// //         direction reverse = {0, 130, 0, 130};
// //         bak()
// //     }
// //     else if ( myData.a < 341 && myData.a > 171){ //Venstre Joystick 2/3 tilbage, pwm 200
// //         direction reverse = {0, 200, 0, 200};
// //         bak()
// //     }
// //     else if ( myData.a <= 171){ //Venstre Joystick fuld 3/3 tilbage, pwm 255
// //         direction reverse = {0, 255, 0, 255};
// //         bak()
// //     } 
// // }

// // void directionJoyConrol(){
// //     if ( myData.d >= 850){ //Højre Joystick fuld 3/3 til venstre, pwm 255
// //         direction forward = {1, 0, 1, 0};
// //         direction reverse = {0, 1, 0, 1};
// //         venstre();
// //     }
// //     else if (myData.d >= 680 && myData.d <850){ //Højre Joystick 2/3 til venstre, pwm 200
// //         direction forward = {1, 0, 1, 0};
// //         direction reverse = {0, 1, 0, 1};
// //         venstre();
// //     }
// //     else if (myData.d >512 && myData.d < 680){ //Højre Joystick 1/3 til venstre, pwm 125 
// //         direction forward = {1, 0, 1, 0};
// //         direction reverse = {0, 1, 0, 1};
// //         venstre();
// //     }
// //     else if (myData.d == 512){ //Højre Joystick neutral
// //         direction forward = {0, 0, 0, 0};
// //         direction reverse = {0, 0, 0, 0};
// //         neutral();
// //     }
// //     else if (myData.d < 512 && myData.d >= 341 ){ //Højre Joystick 1/3 til højre, pwm 125
// //         direction forward = {125, 0, 125, 0};
// //         direction reverse = {0, 125, 0, 125};
// //         hoejre();
// //     }
// //     else if ( myData.d < 341 && myData.d > 171){ //Højre Joystick 2/3 til højre, pwm 200
// //         direction forward = {200, 0, 200, 0};
// //         direction reverse = {0, 200, 0, 200};
// //         hoejre();
// //     }
// //     else if ( myData.d <= 171) { //Højre Joystick fuld 3/3 til højre, pwm 255
// //         direction forward = {255, 0, 255, 0};
// //         direction reverse = {0, 255, 0, 255};
// //         hoejre();
// //     }
// // }
// #include <sensor.h>
// #include <iostream>
// //#include <receiver.h>
// int motorSpeed1;
// int motorSpeed2;
// struct hbridge
// {
//     const int motorPinA1;
//     const int motorPinA2;
//     const int motorPinB1;
//     const int motorPinB2;
// };

// struct direction 
// { 
//     int A1Val;
//     int A2Val;
//     int B1Val;
//     int B2Val;
// };

// void printMotorPins(hbridge motorPins) 
// {
//     std::cout << motorPins.motorPinA1 << std::endl;
//     std::cout << motorPins.motorPinA2 << std::endl;
//     std::cout << motorPins.motorPinB1 << std::endl;
//     std::cout << motorPins.motorPinB2 << std::endl;
// };

// void initMotors (hbridge motorPins)
// {
//     pinMode(motorPins.motorPinA1, OUTPUT);
//     pinMode(motorPins.motorPinA2, OUTPUT);
//     pinMode(motorPins.motorPinB1, OUTPUT);
//     pinMode(motorPins.motorPinB2, OUTPUT);
// };

// void steering (hbridge motorPins, direction pinValues)
// {
//     analogWrite(motorPins.motorPinA1, pinValues.A1Val);
//     analogWrite(motorPins.motorPinA2, pinValues.A2Val);
//     analogWrite(motorPins.motorPinB1, pinValues.B1Val);
//     analogWrite(motorPins.motorPinB2, pinValues.B2Val);
// };

// hbridge leftWheels = {2, 15, 25, 26};
// hbridge rightWheels = {23, 19, 5, 18};

