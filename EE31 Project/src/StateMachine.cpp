#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "Functions.h"
#include "Pins.h"

#define NUM_STATES  7

static volatile int prevState;
static volatile int currState;

Adafruit_NeoPixel strip(1, LED_PIN, NEO_GRB + NEO_KHZ800);


void stateMachineSetup() 
{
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

void stateMachineLoop1() 
{
    switch (currState) {
        case 0: { // Moves forward until hits a wall, switch to next state after
            if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 255, 0)); // green
                strip.show();
                delay(1000);
                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();

                motorForward(50);
            }

            if (senseIR()) {
                motorSpin(30, 0);
                delay(1600);
                motorStop();
                currState = 2;
            }
            break;
        }

        case 2: {// Step 3 look for blue
             if (currState != prevState) {
                prevState = currState;

                motorForward(50);
            }

            // static uint32_t prevMs = 0;
            // uint32_t currMs = millis();
            // if ((currMs - prevMs) < 20) break;

            if (sensorFindColor(3)) { // blue = 3
                webSocketSendCommand("BITBANGER:blue lane found");

                delay(100);
                motorSpin(30, 1); // Bot 1 Turns left
                delay(600);
                //motorStop();
                currState = 3;
            }
            //prevMs = currMs;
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
                delay(700);
                motorStop();
                currState = 4;
            }
            break;
        }

        case 4: { // Step 5: move forward until you find the yellow line
            static bool foundYellow; 

            if (currState != prevState) {
                prevState = currState;

                foundYellow = false;

                motorForward(50);
            }

            static uint32_t prevMs = 0;
            uint32_t currMs = millis();
            if ((currMs - prevMs) < 20) break;

            if (!foundYellow && sensorFindColor(2)) { // Yellow = 2
                delay(400); // move more onto the yellow line
                motorSpin(30, 1); //turns left
                delay(800);
                motorStop();
                foundYellow = true;
                //currState = 5; // from websocket CHANGE FOR SOLO
            }

            prevMs = currMs;
            break;
        }

        case 5: {// Step 6: Follow yellow until wall

            if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 255, 0));
                strip.show();
                delay(500);
                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();

                sensorFollowColor(2); // follows yellow line
            }

            if (senseIR()) { // wall found
                sensorFollowColor(0);
                motorSpin(30, 1); // red turns left
                delay(800); // BLOCKING
                motorStop();
                currState = 6;
            }
            break;
        }

        case 6: {// Step 7: Move forward until you find the wall
            if (currState != prevState) {
                prevState = currState;

                motorForward(50);
            }

            if (senseIR()) {
                motorStop();
                
                strip.setPixelColor(0, strip.Color(255, 0, 0));
                strip.show();
                delay(500);
                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();

                webSocketSendCommand("BITBANGER:bot returned");
                currState = 7;
            }
            break;
        }

        case 7: { // Waiting for bot 2 returned signal
            if (currState != prevState) {
                prevState = currState;

                motorStop();
            }
            break;
        }

        case 8: {
            if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 0, 255));
                strip.show();
                delay(500);
                strip.setPixelColor(0, strip.Color(0, 0, 255));
                strip.show();
            }
            break;
        }

        default:
            break;
    }
}

void stateMachineLoop2() 
{
    switch (currState) {
        case 0: { // Moves forward until hits a wall, switch to next state after
            if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();

                motorStop();
                //currState = 1; // from websocket
            }

            break;
        }

        case 1: { 
             if (currState != prevState) {
                prevState = currState;
                delay(2500);
                strip.setPixelColor(0, strip.Color(0, 255, 0)); // green
                strip.show();
                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();
                motorForward(50);
            }

            if (senseIR()) { // blue = 3
                motorSpin(30, 1);
                delay(1600);
                motorStop();
                currState = 2;
            }
            break;
        }

        case 2: {
            static bool pass;
            if (currState != prevState) {
                prevState = currState;
                pass = false;
                motorForward(50);
            }

            static uint32_t prevMs = 0;
            uint32_t currMs = millis();
            if ((currMs - prevMs) < 50) break;

            if (sensorFindColor(1) && !pass) { // red = 1
                delay(600);
                pass = true;
            }
            if(sensorFindColor(1) && pass){
                webSocketSendCommand("BITBANGER:red lane found");

                delay(100);
                motorSpin(30, 0); //Red robot turns left, blue turns right
                delay(500);
                //motorStop();
                currState = 3;
            }
            prevMs = currMs;
            break;
        }

        case 3: { // Step 4: follow the red line
            static bool stopped;
            if (currState != prevState) {
                prevState = currState;
                stopped = false;
                sensorFollowColor(1); // moves forward and follows the red line
            }

            if (senseIR() && !stopped) {
                stopped = true;
                sensorFollowColor(0);
                motorSpin(30, 0); //Red robot turns left, blue turns right
                delay(700);
                motorStop();
                //currState = 4;
            }
            break;
        }

        case 4: { // Step 5: move forward until you find the yellow line
            static bool foundYellow; 

            if (currState != prevState) {
                prevState = currState;

                foundYellow = false;
                motorForward(50);
            }

            static uint32_t prevMs = 0;
            uint32_t currMs = millis();
            if ((currMs - prevMs) < 50) break;

            if (!foundYellow && sensorFindColor(2)) { // Yellow = 2
                delay(400); // move more onto the yellow line
                motorSpin(30, 0); //turns right
                delay(700);
                motorStop();
                foundYellow = true;
                currState = 5;
            }
            prevMs = currMs;

            break;
        }

        case 5: { // Step 6: Follow yellow until wall

            if (currState != prevState) {
                prevState = currState;

                sensorFollowColor(2); // follows yellow line
            }
            senseColor();
            if (senseIR()) { // wall found
                sensorFollowColor(0);
                motorSpin(30, 0); // turns right
                delay(900); // BLOCKING
                motorStop();
                currState = 6;
            }
            break;
        }

        case 6: { // Step 7: Move forward until you find the wall
            if (currState != prevState) {
                prevState = currState;

                motorForward(50);
            }

            if (senseIR()) {
                motorStop();
                
                strip.setPixelColor(0, strip.Color(255, 0, 0));
                strip.show();
                delay(500);
                strip.setPixelColor(0, strip.Color(0, 0, 0));
                strip.show();

                webSocketSendCommand("BITBANGER:bot 2 returned");
                currState = 7;
            }
            break;
        }

        case 7: { // Waiting for bot 2 returned signal
            if (currState != prevState) {
                prevState = currState;

                motorStop();
            }
            break;
        }


        default:
            break;
    }
}