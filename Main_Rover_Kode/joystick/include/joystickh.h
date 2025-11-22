#include <Arduino.h>


#define RVRX_PIN  39 // ESP32 pin GPIO39 (ADC3) connected to VRX pin
#define RVRY_PIN  36 // ESP32 pin GPIO36 (ADC0) connected to VRY pin
#define Rknap 19
#define LVRX_PIN  33 // ESP32 pin GPIO39 (ADC3) connected to VRX pin
#define LVRY_PIN  34 // ESP32 pin GPIO36 (ADC0) connected to VRY pin
#define Lknap 17
int valueXR = 0; // to store the X-axis value
int valueYR = 0; // to store the Y-axis value
bool valueR = 0;
int valueXL = 0; // to store the X-axis value
int valueYL = 0; // to store the Y-axis value
bool valueL = 0;

void startjoy() {
  Serial.begin(9600);

  // Set the ADC attenuation to 11 dB (up to ~3.3V input)
  analogSetAttenuation(ADC_11db);
  analogReadResolution(10);
  pinMode(Lknap, INPUT_PULLUP);
  pinMode(Rknap, INPUT_PULLUP);
}

void readAndPrintJoystickData() {
  // Read X and Y analog values
  int valueXR = analogRead(RVRX_PIN);
  int valueYR = analogRead(RVRY_PIN);
  int valueXL = analogRead(LVRX_PIN);
  int valueYL = analogRead(LVRY_PIN);

  // Print data to Serial Monitor
  Serial.print("x R = ");
  Serial.print(valueXR);
  Serial.print(", y R = ");
  Serial.println(valueYR);
  Serial.print("x L = ");
  Serial.print(valueXL);
  Serial.print(", y L = ");
  Serial.println(valueYL);

  // Read Button state [0,1]
  int valueR = digitalRead(Rknap);
  int valueL = digitalRead(Lknap);

  // Print Button states
  Serial.print(" | Button:");
  Serial.println(valueR, DEC);
  Serial.println(valueL, DEC);

  // Add delay
  delay(200);
}