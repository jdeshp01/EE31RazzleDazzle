#include <Arduino.h>
#include <WebSocketsClient.h>
#include <Adafruit_NeoPixel.h>
#include "Functions.h"
#include "Pins.h"

extern bool connected;

void setup() 
{
    motorSetup();
    Serial.begin(115200);


    //sensorSetup();
    webSocketSetup();
}


void loop() 
{
    webSocketLoop(); // Continuously checks if a message from partner robot was sent.

}
