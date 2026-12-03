#include <Arduino.h>
#include "Pins.h"
#include "Functions.h"


static int ambient = 110;
static int colors[3] = {0,0,0}; // r=1, y=2, b=3,nc=0 left is index 0, right is index 2
static int firstyellowl;
static int firstbluel;
static int firstredl;
static int yellowl;
static int bluel;
static int redl;
static int firstyellowm;
static int firstbluem;
static int firstredm;
static int yellowm;
static int bluem;
static int redm;
static int firstyellowr;
static int firstbluer;
static int firstredr;
static int yellowr;
static int bluer;
static int redr;

static int color2follow; 

bool senseIR();
static void senseColor();

void sensorFollowColor(int x) {
    color2follow = x;
}

void sensorSetup()
{
    analogReadResolution(12);
    analogSetPinAttenuation(5, ADC_6db);
    analogSetPinAttenuation(6,ADC_6db);
    analogSetPinAttenuation(7,ADC_6db);
    analogSetPinAttenuation(4,ADC_0db);

    pinMode(42, OUTPUT);//yellow
    pinMode(41, OUTPUT);//blue
    pinMode(40, OUTPUT);//red

    bool enable = true;;
    while (enable) {
        int x1 = analogReadMilliVolts(4);
        int x2 = analogReadMilliVolts(4);
        int x3 = analogReadMilliVolts(4);
        int x4 = analogReadMilliVolts(4);
        int x = (x1 + x2 + x3 + x4) >> 2;
        if (x4 - x1 <= 3 && x1 - x4 <= 3) {
            enable = false;
            ambient = x;
            Serial.printf("IR Enabled!, ambient = %d\n", ambient);
        }
    }

    digitalWrite(42,HIGH);
    digitalWrite(41,LOW);
    digitalWrite(40,LOW);
    delay(3);
    firstyellowr = analogReadMilliVolts(6);
    firstyellowm = analogReadMilliVolts(7);
    firstyellowl = analogReadMilliVolts(5);
    //Serial.printf("Yellow: %d\n", yellowr);
    //delay(1);
    digitalWrite(42,LOW);
    digitalWrite(41,HIGH);
    digitalWrite(40,LOW);
    delay(3);
    firstbluer = analogReadMilliVolts(6);
    firstbluem = analogReadMilliVolts(7);
    firstbluel = analogReadMilliVolts(5);
    //Serial.printf("Blue: %d\n", bluer);
    //delay(1);
    digitalWrite(42,LOW);
    digitalWrite(41,LOW);
    digitalWrite(40,HIGH);
    delay(3);
    firstredr = analogReadMilliVolts(6);
    firstredm = analogReadMilliVolts(7);
    firstredl = analogReadMilliVolts(5);
    digitalWrite(42,LOW);
    digitalWrite(41,LOW);
    digitalWrite(40,LOW);

    color2follow = 0;
}

bool senseIR() {
    int x1 = analogReadMilliVolts(4);
    int x2 = analogReadMilliVolts(4);
    int x3 = analogReadMilliVolts(4);
    int x4 = analogReadMilliVolts(4);
    int x = (x1+x2+x3+x4) >> 2;
    //Serial.printf("Ambient: %d\n",ambient);
    //Serial.printf("Reading: %d\n", x);
    if (x > ambient + 200) {
        return true;
    } else {
        return false;
    }
}

void senseColor() {
    digitalWrite(42,HIGH);
    digitalWrite(41,LOW);
    digitalWrite(40,LOW);
    delay(1);
    yellowr = analogReadMilliVolts(6);
    yellowm = analogReadMilliVolts(7);
    yellowl = analogReadMilliVolts(5);
    //Serial.printf("Yellow: %d\n", yellowr);
    //delay(1);
    digitalWrite(42,LOW);
    digitalWrite(41,HIGH);
    digitalWrite(40,LOW);
    delay(1);
    bluer = analogReadMilliVolts(6);
    bluem = analogReadMilliVolts(7);
    bluel = analogReadMilliVolts(5);
    //Serial.printf("Blue: %d\n", bluer);
    //delay(1);
    digitalWrite(42,LOW);
    digitalWrite(41,LOW);
    digitalWrite(40,HIGH);
    delay(1);
    redr = analogReadMilliVolts(6);
    redm = analogReadMilliVolts(7);
    redl = analogReadMilliVolts(5);
    //delay(1);
    //Serial.printf("Red: %d\n", redr);
    digitalWrite(42,LOW);
    digitalWrite(41,LOW);
    digitalWrite(40,LOW);
    if (redr > firstredr + 80){
        //Serial.printf("YELLOW DETECTED RIGHT!\n");
        colors[2] = 2;
    }
    else if (bluer > firstbluer + 80){
        //Serial.printf("BLUE DETECTED RIGHT!\n");
        colors[2] = 3;
    }
    else if(redr > firstredr + 20 & redr < firstredr + 80){
        //Serial.printf("RED DETECTED RIGHT!\n");
        colors[2] = 1;
    }
    else{
        colors[2] = 0;
    }
    if (redm > firstredm + 120 & bluem > firstbluem + 30){
        //Serial.printf("YELLOW DETECTED MIDDLE!\n");
        colors[1] = 2;
    }
    else if(redm > firstredm + 40 & !(yellowm > firstyellowm + 20) & !(bluem > firstbluem + 100)){
        //Serial.printf("RED DETECTED MIDDLE!\n");
        colors[1] = 1;
    }
    else if (bluem > firstbluem + 100){
        //Serial.printf("BLUE DETECTED MIDDLE!\n");
        colors[1] = 3;
    }
    else{
        colors[1] = 0;
    }
    if (redl > firstredl + 600 & !(bluel > firstbluel + 500)){
        //Serial.printf("YELLOW DETECTED LEFT!\n");
        colors[0] = 2;
    }
    else if(redl > firstredl + 200 & !(bluel > firstbluel + 800) & !(yellowl > firstyellowl + 100)){
        //Serial.printf("RED DETECTED LEFT!\n");
        colors[0] = 1;
    }
    else if (bluel > firstbluel + 800){
        //Serial.printf("BLUE DETECTED LEFT!\n");
        colors[0] = 3;
    }
    else{
        colors[0] = 0;
    }
}

void sensorLoop() 
{
    if (color2follow == 0) return;
    
    senseColor();
    // following color 1
    if (colors[1] == color2follow) { // middle is good
        if (colors[0] == color2follow && colors[2] != color2follow) motorTurn(30,60); 
        else if (colors[0] != color2follow && colors[2] == color2follow) motorTurn(60,30);
        else motorForward(30);
    }
    else if (colors[2] == color2follow) motorTurn(90,30); // only right
    else if (colors[0] == color2follow) motorTurn(30,80); // only left
    else motorSpin(30, 1);
}

bool sensorFindColor(int color) {
    senseColor();

    if (colors[0] == color || colors[1] == color || colors[2] == color)
        return true;
    return false;
}

