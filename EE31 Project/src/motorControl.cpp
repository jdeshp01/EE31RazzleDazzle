#include <Arduino.h>
#include <WebSocketsClient.h>
#include <Adafruit_NeoPixel.h>

//function to initialize PWM to the motor, choose channel, pin and number of bits
void initializeMotor(int pin, int channel, int freq, int resolution_bits){
    ledcSetup(channel, freq, resolution_bits); 
    ledcAttachPin(pin, channel);
}

//sets motor duty cycle, takes in forward and backward channels as well as number of bits
// total counter is equal to 2^res_bits. ex: res_bits = 2, total counter = 4, ranges from 0-3. 4-1=3. Duty cycles maxes out at 3. 
// speed (0 to 100)
void setMotorSpeed(int speed, int channel_driving, int channel_idle, int resolution_bits){
    ledcWrite(channel_idle, 0);//set backward to zero to avoid shorting
    ledcWrite(channel_driving, ((1 << resolution_bits) - 1) * speed/100);//set duty cycle
}

//stops motor
void stopMotor(int channel1, int channel2){
    ledcWrite(channel1, 0);//set to zero
    ledcWrite(channel2, 0);//set to zero
}