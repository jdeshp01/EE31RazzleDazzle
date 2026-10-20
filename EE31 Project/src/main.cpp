#include <Arduino.h>
#include <WebSocketsClient.h>
#include <Adafruit_NeoPixel.h>
#include "MotorControl.h"


void webSocketSetup();
void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
void webSocketLoop();
void stateMachineSetup();
void stateMachineLoop();


//setup file, initializes the forward and backward channels
void setup() 
{
    Serial.begin(115200);

    webSocketSetup();
    stateMachineSetup();
    motorSetup();
    
    delay(5000);
    motorForward(30);

    // ir sensor
    analogReadResolution(12);
    analogSetPinAttenuation(5, ADC_0db);
}

//loop tests if motor works
void loop() 
{
    webSocketLoop();
    stateMachineLoop();
    motorLoop();

    // int ambient = 110;
    // bool enable = false;
    // while (true) {
    //     delay(50);
    //     int x1 = analogReadMilliVolts(5);
    //     int x2 = analogReadMilliVolts(5);
    //     int x3 = analogReadMilliVolts(5);
    //     int x4 = analogReadMilliVolts(5);
    //     int x = (x1+x2+x3+x4) >> 2;
    //     Serial.printf("Voltage: %d\n", x);
    //     Serial.printf("Ambient Voltage: %d\n", ambient);
    //     if (x4-x1 <= 3 && x1-x4 <= 3 && !enable) {
    //         ambient = x;
    //         enable = true;
    //         Serial.printf("Enabled!\n");
    //     }
    //     else if (x > ambient + 20 && enable) {
    //         Serial.printf("Voltage: %d\n", x);
    //         Serial.printf("Ambient Voltage: %d\n", ambient);
    //         motorStop();
    //         while (true) {
    //             delay(1000);
    //             Serial.printf("STOPPED!\n");
    //             Serial.printf("Voltage: %d\n", x);
    //             Serial.printf("Ambient Voltage: %d\n", ambient);
    //         }
    //     }
    // }
}
