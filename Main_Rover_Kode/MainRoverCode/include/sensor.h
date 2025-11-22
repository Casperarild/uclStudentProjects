#include <Wire.h>
#include <Arduino.h>

// Set I2C bus to use: Wire, Wire1, etc.
#define WIRE Wire
#define XSHUT_PIN 17
#define XSHUT_PIN2 16
// Define the I2C addresses
#define ORIGINAL_ADDRESS 0x29  // Default address of VL53L0X
#define NEW_ADDRESS 0x30   
#define NEW_ADDRESS2 0x31       // Example new address (you can change this)


void I2Cskift(){
  // Start Serial communication for debugging
  Serial.begin(9600);
  while (!Serial);

  // Initialize I2C
  Wire.begin();

  // Initialize the XSHUT pin
  pinMode(XSHUT_PIN, OUTPUT);

  // Shutdown the VL53L0X by pulling XSHUT LOW
  digitalWrite(XSHUT_PIN, LOW);
  delay(10);  // Wait for the sensor to power down

  // Power the VL53L0X back on by pulling XSHUT HIGH
  digitalWrite(XSHUT_PIN, HIGH);
  delay(10);  // Wait for the sensor to restart

  // Now change the I2C address
  Wire.beginTransmission(ORIGINAL_ADDRESS);  // Communicate with the original address
  Wire.write(0x8A);                         // Register to change address (0x8A)
  Wire.write(NEW_ADDRESS);                  // New address
  Wire.endTransmission();

  // Wait for the sensor to update its address
  delay(100);

  // Now the sensor should be available at the new address
  Serial.println("I2C address changed successfully.");
    // Initialize the XSHUT pin
  pinMode(XSHUT_PIN2, OUTPUT);

  // Shutdown the VL53L0X by pulling XSHUT LOW
  digitalWrite(XSHUT_PIN2, LOW);
  delay(10);  // Wait for the sensor to power down

  // Power the VL53L0X back on by pulling XSHUT HIGH
  digitalWrite(XSHUT_PIN2, HIGH);
  delay(10);  // Wait for the sensor to restart

  // Now change the I2C address
  Wire.beginTransmission(ORIGINAL_ADDRESS);  // Communicate with the original address
  Wire.write(0x8A);                         // Register to change address (0x8A)
  Wire.write(NEW_ADDRESS2);                  // New address
  Wire.endTransmission();

  // Wait for the sensor to update its address
  delay(100);

  // Now the sensor should be available at the new address
  Serial.println("I2C address2 changed successfully.");
  }

void skan() {
  WIRE.begin();

  Serial.begin(9600);
  while (!Serial)
     delay(10);
  Serial.println("\nI2C Scanner");
}

void printskan() {
  byte error, address;
  int nDevices;

  Serial.println("Scanning...");

  nDevices = 0;
  for(address = 1; address < 127; address++ )
  {
    // The i2c_scanner uses the return value of
    // the Write.endTransmisstion to see if
    // a device did acknowledge to the address.
    WIRE.beginTransmission(address);
    error = WIRE.endTransmission();

    if (error == 0)
    {
      Serial.print("I2C device found at address 0x");
      if (address<16)
        Serial.print("0");
      Serial.print(address,HEX);
      Serial.println("  !");

      nDevices++;
    }
    else if (error==4)
    {
      Serial.print("Unknown error at address 0x");
      if (address<16)
        Serial.print("0");
      Serial.println(address,HEX);
    }
  }
  if (nDevices == 0)
    Serial.println("No I2C devices found\n");
  else
    Serial.println("done\n");

  delay(1000);           // wait 5 seconds for next scan
}
#include <VL53L0X.h>

VL53L0X sensor1;
VL53L0X sensor2;
#define Sensor1Add 0x30
#define Sensor2Add 0x31
 

void startsens() {
  // Initialize Wire (I2C communication)
  Wire.begin();

  // Initialize sensor 1
  sensor1.setAddress(Sensor1Add);
  sensor1.init();
  sensor1.setTimeout(5000);

  // Initialize sensor 2
  sensor2.setAddress(Sensor2Add);
  sensor2.init();
  sensor2.setTimeout(5000);

  // Check if both sensors are initialized successfully
  if (!sensor1.init() || !sensor2.init()) {
    Serial.println("Failed to detect and initialize one or both sensors!");
    while (1);  // Stop execution if any sensor isn't initialized
  }

  // Start single-shot measurement for both sensors
}

void sensorprint() {
  // Wait for measurement from sensor 1
 int distance1 = sensor1.readRangeSingleMillimeters();
  if (sensor1.timeoutOccurred()) {
    Serial.println("Sensor 1 timeout occurred.");
  } else {
    Serial.print("Sensor 1 Distance: ");
    Serial.println(distance1);
  }

  // Wait for measurement from sensor 2
  int distance2 = sensor2.readRangeSingleMillimeters();
  if (sensor2.timeoutOccurred()) {
    Serial.println("Sensor 2 timeout occurred.");
  } else {
    Serial.print("Sensor 2 Distance: ");
    Serial.println(distance2);
  }

  delay(250);  // Delay between measurements
}