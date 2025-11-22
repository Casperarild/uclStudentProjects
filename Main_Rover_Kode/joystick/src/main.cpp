#include <Arduino.h>
#include <joystickh.h>
#include <esp_now.h>
#include <WiFi.h>

// REPLACE WITH YOUR RECEIVER MAC Address
uint8_t broadcastAddress[] = {0xD0, 0xEF, 0x76, 0xEF, 0xD6, 0x54};

// Structure example to send data
// Must match the receiver structure
typedef struct struct_message {
  int a;
  int b;
  bool c;
  int d;
  int e;
  bool f;
} struct_message;

// Create a struct_message called myData
struct_message myData;
struct_message prevData;

esp_now_peer_info_t peerInfo;

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}
 
void setup() {
  // Init Serial Monitor
  startjoy();
 
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
  prevData.a = -1;
  prevData.b = -1;
  prevData.c = false;
  prevData.d = -1;
  prevData.e = -1;
  prevData.f = true;
}
 
void loop() {
  readAndPrintJoystickData();
  myData.a = analogRead(LVRX_PIN);
  myData.b = analogRead(LVRY_PIN);
  myData.c = digitalRead(Lknap);
  myData.d = analogRead(RVRX_PIN);
  myData.e = analogRead(RVRY_PIN);
  myData.f = digitalRead(Rknap);
  
 bool sendData = false;

  // Check if integer values (a, b, d, e) have changed by 5 or more
  if (abs(myData.a - prevData.a) >= 5 || abs(myData.b - prevData.b) >= 5 || 
      abs(myData.d - prevData.d) >= 5 || abs(myData.e - prevData.e) >= 5) {
    sendData = true;
  }
  // Check if boolean values (c, f) have changed
  else if (myData.c != prevData.c || myData.f != prevData.f) {
    sendData = true;
  }

  // If data has changed, send it via ESP-NOW
  if (sendData) {
    esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
    if (result == ESP_OK) {
      Serial.println("Sent with success");
    } else {
      Serial.println("Error sending the data");
    }

    // Update the previous data with the current data
    prevData = myData;
  }

  // Add a delay to prevent too frequent checks (optional)
  delay(20);
}
