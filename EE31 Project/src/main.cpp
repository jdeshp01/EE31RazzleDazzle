#include <Arduino.h>
#include <WebSocketsClient.h>
#include <Adafruit_NeoPixel.h>
#include "Functions.h"
#include "Pins.h"


void setup() 
{
    Serial.begin(115200);

    webSocketSetup();
    stateMachineSetup();
    motorSetup();
    //sensorSetup();

    //motorForward(30);
    delay(5000);
}


void loop() 
{
    webSocketLoop(); // Continuously checks if a message from partner robot was sent.
    stateMachineLoopTemp(); // Continuously runs the movement logic based on the current state.
   // motorLoop(); // Continuously adjusts the right motor speed when the robot should move straight.
    //sensorLoop(); // Continuously follows a color
}
