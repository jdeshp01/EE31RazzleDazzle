#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "Functions.h"
#include "Pins.h"

#define NUM_STATES  7

static volatile int prevState;
static volatile int currState;

Adafruit_NeoPixel strip(1, LED_PIN, NEO_GRB + NEO_KHZ800);

// static volatile bool interrupt = false;
// static unsigned long lastButtonTime = 0;
// static const unsigned long releasetime = 200;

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

void stateMachineSetup() 
{
    //pinMode(BUTTON_PIN, INPUT_PULLUP);
    //attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);
    strip.begin();
    strip.setBrightness(50);
    strip.setPixelColor(0, strip.Color(0, 0, 0));
    strip.show();

    prevState = -1;
    currState = 0;
}

void stateMachineMoveState(int newState) 
{
    if (newState >= 0 && newState < NUM_STATES) {
        currState = newState;
    }
}

void stateMachineLoop() 
{
    switch (currState) {
        case 0: { // Moves forward until hits a wall, switch to next state after
            if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 0, 0)); // red
                strip.show();

                delay(5000);

                strip.setPixelColor(0, strip.Color(0, 255, 0)); // green
                strip.show();
                delay(1000);
                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();

                //webSocketSendCommand("BITBANGER:MOVE:0");
                motorForward(50);
            }

            if (senseIR()) {
                motorSpin(30, 0);
                delay(1500);
                currState = 2;
            }
            break;
        }

        case 2: {// Step 3 look for blue
             if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 0, 255));
                strip.show();

                motorForward(50);
            }

            if (sensorFindColor(3)) { // blue = 3
                webSocketSendCommand("BITBANGER:blue lane found");
                delay(100);
                motorSpin(30, 1); //Red robot turns left, blue turns right
                delay(500);
                currState = 3;
            }
            break;
        }

        case 3: { // Step 4: follow the blue line
            if (currState != prevState) {
                prevState = currState;

                sensorFollowColor(3); // moves forward and follows the blue line
            }

            if (senseIR()) {
                sensorFollowColor(0);
                motorSpin(30, 1); //Red robot turns left, blue turns right
                delay(800);
                currState = 4;
            }
            break;
        }

        case 4: { // Step 5: move forward until you find the yellow line
            static bool foundYellow; 

            if (currState != prevState) {
                prevState = currState;
                foundYellow = false;

                strip.setPixelColor(0, strip.Color(255, 255, 0));
                strip.show();

                motorForward(50);
            }

            if (!foundYellow && sensorFindColor(2)) { // Yellow = 2
                delay(500); // move more onto the yellow line
                motorSpin(30, 1); //turns left
                delay(700);
                motorStop();
                foundYellow = true;
                //currState = 5; from websocket
            }

            break;
        }

        case 5: {// Step 6: Follow yellow until wall

            if (currState != prevState) {
                prevState = currState;

                //webSocketSendCommand("BITBANGER:acknowledged");
                sensorFollowColor(2); // follows yellow line
            }

            if (senseIR()) { // wall found
                sensorFollowColor(0);
                motorSpin(30, 1); // red turns left
                delay(900); // BLOCKING
                currState = 6;
            }
            break;
        }

        case 6: {// Step 7: Move forward until you find the wall
            if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();

                motorForward(50);
            }

            if (senseIR()) {
                motorStop();
                webSocketSendCommand("BITBANGER:bot returned");
                currState = 7;
            }
            break;
        }

        case 7: {// END
            strip.setPixelColor(0, strip.Color(0, 0, 0));
            motorStop();
            break;
        }

        default:
            break;
    }
}

// Remotely Commanded Bot Motions (Bot 1)

