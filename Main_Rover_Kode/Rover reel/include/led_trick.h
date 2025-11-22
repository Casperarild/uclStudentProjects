#include <Arduino.h>

void baklys(int LED) {
digitalWrite(LED, LOW);
delay(500);
digitalWrite(LED, HIGH);
delay(500);
}
void forlygter() {

}

void fade_up(int LED) {
    for(int dutyCycle = 0; dutyCycle <= 255; dutyCycle++){
    analogWrite(LED, dutyCycle);
    delay(10);
}
}

void fade_down(int LED) {
    for(int dutyCycle = 255; dutyCycle >= 0; dutyCycle--){
    analogWrite(LED, dutyCycle);
    delay(10);
}
}