
// Published values for MG90 servos; adjust if needed
const int minUs = 500;
const int maxUs = 2500;

// Pins for the servos
const int servo_turn_pin = 27;
const int servo_height_pin = 12;
const int servo_move_pin = 14;
const int servo_grabber_pin = 13;

//position in degrees
int ServoPosTurn;
int ServoPosHeight;
int ServoPosMove;
int ServoPosGrabber;

const int ServoChannel1 = 1;
const int ServoChannel2 = 2;
const int ServoChannel3 = 3;
const int ServoChannel4 = 4;


void startServoLedc() {
  ledcSetup(ServoChannel1, 50, 12);
  ledcSetup(ServoChannel2, 50, 12);
  ledcSetup(ServoChannel3, 50, 12);
  ledcSetup(ServoChannel4, 50, 12);

  ledcAttachPin(servo_turn_pin, ServoChannel1);
  ledcAttachPin(servo_height_pin, ServoChannel2);
  ledcAttachPin(servo_move_pin, ServoChannel3);
  ledcAttachPin(servo_grabber_pin, ServoChannel4);
}

const int output_min = 0;
const int output_max = 180;


int mapDegreesToBits(int degrees) {
  int input_min = minUs/(20000.0/4095.0);
  int input_max = maxUs/(20000.0/4095.0);

    return map(degrees, 0, 180, input_min, input_max);
}