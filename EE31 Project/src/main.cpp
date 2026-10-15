#include <Arduino.h>
#include <WebSocketsClient.h>
#include <Adafruit_NeoPixel.h>
#include "MotorControl.h"


void webSocketSetup();
void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
void webSocketLoop();
void stateMachineSetup();
void stateMachineLoop();
void motorLoop();


//setup file, initializes the forward and backward channels
void setup() 
{
    Serial.begin(115200);

    //webSocketSetup();
    motorSetup();
    //stateMachineSetup();
    //delay(5000);

    setMotors(50, 50);
}

//loop tests if motor works
void loop() 
{
    //webSocketLoop();
    //stateMachineLoop();
    motorLoop();
}
