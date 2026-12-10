#include <Arduino.h>
#include "Pins.h"
#include "Functions.h"

#define RESOLUTION_BITS                 8
#define LEFT_MOTOR_FORWARD_CHANNEL      0
#define LEFT_MOTOR_BACKWARD_CHANNEL     1
#define RIGHT_MOTOR_FORWARD_CHANNEL     2
#define RIGHT_MOTOR_BACKWARD_CHANNEL    3


static volatile int leftCount  = 0;
static volatile int rightCount = 0;
static volatile uint8_t leftPrevAB  = 0;
static volatile uint8_t rightPrevAB = 0;
static volatile bool motorCorrection;
static volatile int leftTargetSpeed, rightTargetSpeed;
static volatile float pwmAdjust = 0;
static const int8_t COUNT_TABLE[16] = {
     0, +1, -1,  0, // 00 00, 00 01, 00 10, 00 11
    -1,  0,  0, +1, // 01 00, 01 01, 01 10, 01 11
    +1,  0,  0, -1, // 10 00, 10 01, 10 10, 10 11
     0, -1, +1,  0  // 11 00, 11 01, 11 10, 11 11
};


void IRAM_ATTR leftMotorISR()
{
    uint8_t leftCurrAB = (digitalRead(LEFT_MOTOR_SIGNAL_A) << 1) | digitalRead(LEFT_MOTOR_SIGNAL_B);
    leftCount += COUNT_TABLE[(leftPrevAB << 2) | leftCurrAB] * -1;
    leftPrevAB = leftCurrAB;
}

void IRAM_ATTR rightMotorISR()
{
    uint8_t rightCurrAB = (digitalRead(RIGHT_MOTOR_SIGNAL_A) << 1) | digitalRead(RIGHT_MOTOR_SIGNAL_B);
    rightCount += COUNT_TABLE[(rightPrevAB << 2) | rightCurrAB];
    rightPrevAB = rightCurrAB;
}

void motorSetup()
{
    // 4 PWM output pins to H-Bridge
    // 4 PWM outputs from H-Bridge to M1 and M2 for each encoder.
    ledcSetup(LEFT_MOTOR_FORWARD_CHANNEL, 1000, RESOLUTION_BITS);
    ledcAttachPin(LEFT_MOTOR_FORWARD_PIN, LEFT_MOTOR_FORWARD_CHANNEL);

    ledcSetup(LEFT_MOTOR_BACKWARD_CHANNEL, 1000, RESOLUTION_BITS);
    ledcAttachPin(LEFT_MOTOR_BACKWARD_PIN, LEFT_MOTOR_BACKWARD_CHANNEL);

    ledcSetup(RIGHT_MOTOR_FORWARD_CHANNEL, 1000, RESOLUTION_BITS);
    ledcAttachPin(RIGHT_MOTOR_FORWARD_PIN, RIGHT_MOTOR_FORWARD_CHANNEL);

    ledcSetup(RIGHT_MOTOR_BACKWARD_CHANNEL, 1000, RESOLUTION_BITS);
    ledcAttachPin(RIGHT_MOTOR_BACKWARD_PIN, RIGHT_MOTOR_BACKWARD_CHANNEL);
    motorStop();
    
    // Pins for encoder. Encoder outputs are push-pull, so no pull-ups are needed.
    pinMode(LEFT_MOTOR_SIGNAL_A,  INPUT);
    pinMode(LEFT_MOTOR_SIGNAL_B,  INPUT);
    pinMode(RIGHT_MOTOR_SIGNAL_A, INPUT);
    pinMode(RIGHT_MOTOR_SIGNAL_B, INPUT);

    // Both channels on CHANGE = full 4x quadrature decoding.
    attachInterrupt(digitalPinToInterrupt(LEFT_MOTOR_SIGNAL_A),  leftMotorISR,  CHANGE);
    attachInterrupt(digitalPinToInterrupt(LEFT_MOTOR_SIGNAL_B),  leftMotorISR,  CHANGE);
    attachInterrupt(digitalPinToInterrupt(RIGHT_MOTOR_SIGNAL_A), rightMotorISR, CHANGE);
    attachInterrupt(digitalPinToInterrupt(RIGHT_MOTOR_SIGNAL_B), rightMotorISR, CHANGE);

    leftPrevAB  = (digitalRead(LEFT_MOTOR_SIGNAL_A)  << 1) | digitalRead(LEFT_MOTOR_SIGNAL_B);
    rightPrevAB = (digitalRead(RIGHT_MOTOR_SIGNAL_A) << 1) | digitalRead(RIGHT_MOTOR_SIGNAL_B);
    leftCount = 0;
    rightCount = 0;
}

// Signed speeds, -100..100 (positive = forward)
static void setMotors(int leftSpeed, int rightSpeed)
{
    if (leftSpeed > 100)        leftSpeed = 100;
    else if (leftSpeed < -100)  leftSpeed = -100;
    if (rightSpeed > 100)       rightSpeed = 100;
    else if (rightSpeed < -100) rightSpeed = -100;

    ledcWrite(LEFT_MOTOR_FORWARD_CHANNEL,   (leftSpeed  > 0) ? ((((1 << RESOLUTION_BITS) - 1) * leftSpeed)   / 100) : 0);
    ledcWrite(LEFT_MOTOR_BACKWARD_CHANNEL,  (leftSpeed  < 0) ? ((((1 << RESOLUTION_BITS) - 1) * -leftSpeed)  / 100) : 0);
    ledcWrite(RIGHT_MOTOR_FORWARD_CHANNEL,  (rightSpeed > 0) ? ((((1 << RESOLUTION_BITS) - 1) * rightSpeed)  / 100) : 0);
    ledcWrite(RIGHT_MOTOR_BACKWARD_CHANNEL, (rightSpeed < 0) ? ((((1 << RESOLUTION_BITS) - 1) * -rightSpeed) / 100) : 0);
}

void motorLoop() 
{
    static const float KP = 0.6f;
    static uint32_t prevMs = 0;
    static int prevLeftCount = 0;
    static int prevRightCount = 0;
    
    uint32_t currMs = millis();
    if ((currMs - prevMs) < 50) return;

    noInterrupts();
    int lc = leftCount;
    int rc = rightCount;
    interrupts();

    // Return if no motor correction needed or less than 50 ms have passed
    //Serial.print(motorCorrection);
    if (!motorCorrection) {
        pwmAdjust = 0;
        prevMs = currMs;
        prevLeftCount = lc;
        prevRightCount = rc;
        return;
    } 
    
    // Motor Correction Algorithm
    int dl = lc - prevLeftCount;
    int dr = rc - prevRightCount;
    int error = abs(dl) - abs(dr);        // error > 0 means left is faster
    // Adjust PWM
    pwmAdjust += KP * error;
    pwmAdjust = constrain(pwmAdjust, -50, 50);
    // Set new PWM
    int dir = (rightTargetSpeed >= 0) ? 1 : -1; // speedup & slowdown properly when moving in either direction
    setMotors(leftTargetSpeed, rightTargetSpeed + dir * (int)pwmAdjust);

    // Serial.println("============");
    // Serial.print("Left count: ");
    // Serial.println(dl);
    // Serial.print("Right count: ");
    // Serial.println(dr);
    // Serial.print("Error: ");
    // Serial.println(error);

    // Update 
    prevMs = currMs;
    prevLeftCount  = leftCount;
    prevRightCount = rightCount;
}

void motorStop() 
{
    motorCorrection = false;
    setMotors(0, 0);
}

void motorForward(int speed) 
{
    motorCorrection = true;
    pwmAdjust = 0;
    leftTargetSpeed = speed;
    rightTargetSpeed = speed;
    setMotors(speed, speed);
}

// dir: 0 = CW, 1 = CCW
void motorSpin(int speed, bool dir) 
{
    motorCorrection = false;
    pwmAdjust = 0;
    leftTargetSpeed = dir ? -speed:speed;
    rightTargetSpeed = dir ? speed:-speed;
    setMotors(dir ? -speed:speed, dir ? speed:-speed);
}

void motorTurn(int leftSpeed, int rightSpeed) 
{
    motorCorrection = false;
    setMotors(leftSpeed, rightSpeed);
}