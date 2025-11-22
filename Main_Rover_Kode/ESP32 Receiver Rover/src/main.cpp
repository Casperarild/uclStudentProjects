#include <esp_now.h>
#include <WiFi.h>
#include <servoh.h>

// Structure example to receive data
// Must match the sender structure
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

// callback function that will be executed when data is received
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
  Serial.print("SW1: ");
  Serial.println(myData.g);
  Serial.print("SW2: ");
  Serial.println(myData.h);
  Serial.println();
}
 
void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);
  startservo();
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);
  ServoPosMove = 70;
  ServoPosTurn = 90; 
  
  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));

  
}
 
void loop() {
  if (myData.b > 500 & ServoPosTurn < 180) {
ServoPosTurn+=2;
  }
  else if (myData.b < 400 & ServoPosTurn > 0) {
    ServoPosTurn-=2;
  }
  else if (myData.c == 0 & ServoPosTurn > 90) {
    ServoPosTurn-=2;
  }
  else if (myData.c == 0 & ServoPosTurn < 90) {
    ServoPosTurn+=2;
  }


 if (myData.a > 500 & ServoPosMove < 155) {
ServoPosMove++;
  }
  else if (myData.a < 400 & ServoPosMove > 60) {
    ServoPosMove--;
  }
  else if (myData.c == 0 & ServoPosMove > 70) {
    ServoPosMove--;
  }
  else if (myData.c == 0 & ServoPosMove < 70) {
    ServoPosMove++;
  }
servo_move.write(ServoPosMove);
servo_turn.write(ServoPosTurn);
delay(20);
// Serial.print("ServoMove ");
//  Serial.print(ServoPosMove);
//  Serial.print(" ServoTurn ");
//  Serial.println(ServoPosTurn);

}