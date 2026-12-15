#include <Arduino.h>
#include <WebSocketsClient.h>
#include <Adafruit_NeoPixel.h>
#include "Functions.h"
#include "Pins.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

std::string toSignedStr(int n) {
    if (n < -100 || n > 100)
        throw std::out_of_range("n must be between -100 and 100");

    std::ostringstream os;
    os << std::showpos << std::internal << std::setfill('0') << std::setw(4) << n;
    return os.str();
}


static int xPin = 14;
static int yPin = 13;
static int buttonPin = 12;

static int centerX;
static int centerY;
static int deadzone = 200;

static int speed = 0;
static int steering = 0;
static bool laneFollow = false;

static bool lastButton = HIGH;
static unsigned long lastPress = 0;

void initializeJoystick(){
    pinMode(buttonPin, INPUT_PULLUP);

    analogReadResolution(12);
    analogSetPinAttenuation(xPin, ADC_11db);
    analogSetPinAttenuation(yPin, ADC_11db);

    delay(500);

    centerX = analogRead(xPin);
    centerY = analogRead(yPin);
}

int readAxis(int pin, int center){
    int value = analogRead(pin);

    if(abs(value - center) < deadzone){
        return 0;
    }

    if(value > center){
        return constrain(
            map(value, center + deadzone, 4095, 0, 100),
            0, 100
        );
    }

    return constrain(
        map(value, 0, center - deadzone, -100, 0),
        -100, 0
    );
}

void senseJoystick(){
    steering = readAxis(xPin, centerX);
    speed = -readAxis(yPin, centerY);
}

void sendCommand(){
    static int prevLeft = 0;
    static int prevRight = 0;

    Serial.printf("%d, %d\n", speed, steering);
    int left  = constrain(speed + steering, -100, 100);
    int right = constrain(speed - steering, -100, 100);

    if (left != prevLeft || right != prevRight) {
        std::string msg = "DJKP" + toSignedStr(left) + toSignedStr(right);
        webSocketSendCommand(msg.c_str());
    }
    prevLeft = left;
    prevRight = right;
    //Serial.printf("%d, %d, %d\n", speed, steering, laneFollow);
}

bool firstTimeConnected;
bool continueOn;
uint32_t timer;

void setup(){
    Serial.begin(115200);
    firstTimeConnected = true;
    continueOn = false;
    timer = 0;

    webSocketSetup();
    initializeJoystick();
}

extern bool connected;

void loop() {
    webSocketLoop();
    if (connected) {
        if (firstTimeConnected) {
            timer = millis();
            firstTimeConnected = false;
        }
        uint32_t currMs = millis();
        if (continueOn || (currMs - timer > 5000)) {
            continueOn = true;
            senseJoystick();
            sendCommand();
            delay(1000);
        } 
    }
}