#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// Vars and settins
const int BUTTON_PIN = 16;
const int NUM_STATES = 7;
int currstate = 0;

//Button
volatile bool interrupt = false;
unsigned long lastButtonTime = 0;
const unsigned long releasetime = 200;

//LED
unsigned long lastLedTime = 0;
bool ledOn = false;
int flashesCompleted = 0;
bool waiting = false;
const unsigned long FLASH_TIME = 200;
const unsigned long PATTERN_PAUSE = 1000;


// INTERRUPT
void IRAM_ATTR buttonISR() 
{
    unsigned long currentTime = millis(); 

    if ((currentTime - lastButtonTime) >= releasetime) {
        lastButtonTime = currentTime;

        //Serial.println("Button Pushed");

        currstate++;
        currstate %= 7;

        Serial.print("Button changed state to: ");
        Serial.println(currstate);

        flashesCompleted = 0;
        waiting = false;
        ledOn = false;
    }
}

void goToState(int newState) 
{
    if (newState >= 0 && newState < NUM_STATES) {
        currstate = newState;

        Serial.print("WebSocket command changed state to: ");
        Serial.println(currstate);

        flashesCompleted = 0;
        waiting = false;
        ledOn = false;
    }
}

// SETUP
void stateMachineSetup() 
{
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);

    Serial.println("Initial state: 0");
}

#define LED_PIN     38
#define NUM_LEDS    1
Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void stateMachineLoop() 
{
    switch (currstate) {
        case 0: // Red
            strip.setPixelColor(0, strip.Color(255, 0, 0));
            break;
        case 1: // Orange
            strip.setPixelColor(0, strip.Color(255, 127, 0));
            break;
        case 2: // Yellow
            strip.setPixelColor(0, strip.Color(255, 255, 0));
            break;
        case 3: // Green
            strip.setPixelColor(0, strip.Color(0, 255, 0));
            break;
        case 4: // Blue
            strip.setPixelColor(0, strip.Color(0, 0, 255));
            break;
        case 5: // Indigo
            strip.setPixelColor(0, strip.Color(75, 0, 130));
            break;
        case 6: // Violet
            strip.setPixelColor(0, strip.Color(148, 0, 211));
            break;
        default:
            // Optional: Turn off or handle out-of-range states
            strip.setPixelColor(0, strip.Color(0, 0, 0));
            break;
    }
    strip.show();
}