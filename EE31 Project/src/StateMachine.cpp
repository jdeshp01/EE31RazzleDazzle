#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "Functions.h"
#include "Pins.h"

#define NUM_STATES  7

static int currState = 0;
static int prevState = 0;
volatile bool interrupt = false;
unsigned long lastButtonTime = 0;
const unsigned long releasetime = 200;

Adafruit_NeoPixel strip(1, LED_PIN, NEO_GRB + NEO_KHZ800);

// Interrupt
// void IRAM_ATTR buttonISR() 
// {
//     interrupt = true;
//     unsigned long currentTime = millis(); 

//     if ((currentTime - lastButtonTime) >= releasetime) {
//         lastButtonTime = currentTime;

//         currState++;
//         currState %= 7;

//         Serial.print("State (button): ");
//         Serial.println(currState);
//     }
// }


void stateMachineMoveState(int newState) 
{
    if (newState >= 0 && newState < NUM_STATES) {
        currState = newState;
    }
}

void stateMachineSetup() 
{
    //pinMode(BUTTON_PIN, INPUT_PULLUP);
    //attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);
}


void stateMachineLoop() 
{
    if (currState == prevState)
        return;

    switch (currState) {
        case 0: // Red
            strip.setPixelColor(0, strip.Color(255, 0, 0));
            motorStop();
            prevState = currState;
            break;

        case 1: // Orange
            strip.setPixelColor(0, strip.Color(255, 127, 0));
            motorForward(30);
            prevState = currState;
            break;

        case 2: // Yellow
            strip.setPixelColor(0, strip.Color(255, 255, 0));
            motorForward(-30);
            prevState = currState;
            break;

        case 3: // Green
            strip.setPixelColor(0, strip.Color(0, 255, 0));
            motorSpin(30, 0);
            prevState = currState;
            break;

        case 4: // Blue
            strip.setPixelColor(0, strip.Color(0, 0, 255));
            motorSpin(30, 1);
            prevState = currState;
            break;

        case 5: // Indigo
            strip.setPixelColor(0, strip.Color(75, 0, 130));
            motorTurn(60, 30);
            prevState = currState;
            break;

        case 6: // Violet
            strip.setPixelColor(0, strip.Color(148, 0, 211));
            motorTurn(30, 60);
            prevState = currState;
            break;

        default:
            strip.setPixelColor(0, strip.Color(0, 0, 0));
            motorStop();
            break;
    }
}
