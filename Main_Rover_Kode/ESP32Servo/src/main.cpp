#include <ESP32Servo.h>

// create servo object to control a servo
Servo servo_turn;
Servo servo_height;
Servo servo_move;
Servo servo_grabber;

// Published values for MG90 servos; adjust if needed
int minUs = 500;
int maxUs = 2500;

// Pins for the servos
int servo_turn_pin = 27;
int servo_height_pin = 26;
int servo_move_pin = 32;
int servo_grabber_pin = 33;

//position in degrees
int ServoPosTurn;
int ServoPosHeight;
int ServoPosMove;
int ServoPosGrabber;


void setup() {
  Serial.begin(9600); 

	// Allow allocation of all timers
	ESP32PWM::allocateTimer(0);
	ESP32PWM::allocateTimer(1);
	ESP32PWM::allocateTimer(2);
	ESP32PWM::allocateTimer(3);

  servo_turn.setPeriodHertz(50);
  servo_height.setPeriodHertz(50);
  servo_move.setPeriodHertz(50);
  servo_grabber.setPeriodHertz(50);

  servo_turn.attach(servo_turn_pin, minUs, maxUs);
  servo_height.attach(servo_height_pin, minUs, maxUs);
  servo_move.attach(servo_move_pin, minUs, maxUs);
  servo_grabber.attach(servo_grabber_pin, minUs, maxUs);
}

void loop() {



}