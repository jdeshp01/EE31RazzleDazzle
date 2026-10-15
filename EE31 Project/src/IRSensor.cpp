#include <Arduino.h>


static int ambient;

void initializeIR(){
    analogReadResolution(12);
    analogSetPinAttenuation(5, ADC_0db);
    ambient = analogReadMilliVolts(4);
    Serial.printf("Ambient Voltage: %d\n", ambient);
}