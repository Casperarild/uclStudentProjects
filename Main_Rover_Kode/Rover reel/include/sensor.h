// #include <Wire.h>
// #include <VL53L0X.h>
// #define LED 2
// VL53L0X sensor;

// void startsens()
// {
//   pinMode(LED, OUTPUT);
//   Serial.begin(9600);
//   Wire.begin();

//   sensor.setTimeout(500);
//   if (!sensor.init())
//   {
//     Serial.println("Failed to detect and initialize sensor!");
//     while (1) {}
//   }

//   // Start continuous back-to-back mode (take readings as
//   // fast as possible).  To use continuous timed mode
//   // instead, provide a desired inter-measurement period in
//   // ms (e.g. sensor.startContinuous(100)).
//   sensor.startContinuous();
//     if (sensor.timeoutOccurred()) { Serial.print(" TIMEOUT"); }
//     return;
// }