#include <Arduino.h>
#include <WebSocketsClient.h>
#include <Adafruit_NeoPixel.h>
#include "Functions.h"
#include "Pins.h"


void setup() 
{
    motorSetup();
    Serial.begin(115200);

    //stateMachineSetup();
    
    sensorSetup();

    //delay(5000);
    //webSocketSetup();
}


void loop() 
{
    // webSocketLoop(); // Continuously checks if a message from partner robot was sent.
    // stateMachineLoop(); // Continuously runs the movement logic based on the current state.
    // motorLoop(); // Continuously adjusts the right motor speed when the robot should move straight.
    // sensorLoop(); // Continuously follows a color

    senseColor();
    delay(5);
}
