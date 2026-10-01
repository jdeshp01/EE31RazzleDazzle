#include <Arduino.h>
#include <WebSocketsClient.h>
#include <Adafruit_NeoPixel.h>


void webSocketSetup();
void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);
void webSocketLoop();
void stateMachineSetup();
void stateMachineLoop();
void initializeMotor(int pin, int channel, int freq, int resolution_bits);
void setMotorSpeed(int speed, int channel_driving, int channel_idle, int resolution_bits);
void stopMotor(int channel1, int channel2);


//setup file, initializes the forward and backward channels
void setup() {
    pinMode(7, OUTPUT);
    digitalWrite(7, HIGH);

    Serial.begin(115200);

    stateMachineSetup();
    delay(5000);
    webSocketSetup();

    // Left Motor
    initializeMotor(8, 0, 1000, 8);//forward motor pin 8 on channel 0, 1kHz with 8 bits
    initializeMotor(9, 1, 1000, 8);//backward motor pin 9 on channel 1, 1kHz with 8 bits

    // Right Motor
    initializeMotor(10, 2, 1000, 8);//forward motor pin 10 on channel 2, 1kHz with 8 bits
    initializeMotor(11, 3, 1000, 8);//backward motor pin 11 on channel 3, 1kHz with 8 bits

    setMotorSpeed(30, 0, 1, 8);//go forward at 30% speed, channel 0 is driving
    setMotorSpeed(50, 2, 3, 8);//go forward at 30% speed, channel 2 is driving
}

//loop tests if motor works
void loop() 
{
    webSocketLoop();
    stateMachineLoop();
    // setMotorSpeed(30, 0, 1, 8);//go forward at 30% speed, channel 0 is driving
    // setMotorSpeed(30, 1, 0, 8);//go backward at 30% speed, channel 1 is driving
    // delay(5000);
    
    // setMotorSpeed(30, 2, 3, 8);//go forward at 30% speed, channel 2 is driving
    // delay(5000);
    // setMotorSpeed(30, 3, 2, 8);//go backward at 30% speed, channel 3 is driving
    // delay(5000);
}
