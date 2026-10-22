#include <Arduino.h>
#include "Pins.h"
#include "Functions.h"

#define RESOLUTION_BITS                 8
#define LEFT_MOTOR_FORWARD_CHANNEL      0
#define LEFT_MOTOR_BACKWARD_CHANNEL     1
#define RIGHT_MOTOR_FORWARD_CHANNEL     2
#define RIGHT_MOTOR_BACKWARD_CHANNEL    3


static const int8_t COUNT_TABLE[16] = {
     0, +1, -1,  0, // 00 00, 00 01, 00 10, 00 11
    -1,  0,  0, +1, // 01 00, 01 01, 01 10, 01 11
    +1,  0,  0, -1, // 10 00, 10 01, 10 10, 10 11
     0, -1, +1,  0  // 11 00, 11 01, 11 10, 11 11
};

static volatile int leftCount  = 0;
static volatile int rightCount = 0;
static volatile uint8_t leftPrevAB  = 0;
static volatile uint8_t rightPrevAB = 0;
static volatile bool motorCorrection = true;
static const float KP = 0.6f;
static int leftTargetSpeed, rightTargetSpeed;

static float rotation_distance = 60 * 3.14f; // Rotation distance in mm. 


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
    if (leftSpeed > 255) leftSpeed = 100;
    else if (leftSpeed < -100) leftSpeed = -100;
    if (rightSpeed > 100) rightSpeed = 100;
    else if (rightSpeed < -100) rightSpeed = -100;

    ledcWrite(LEFT_MOTOR_FORWARD_CHANNEL,   leftSpeed  > 0 ? ((((1 << RESOLUTION_BITS) - 1) * leftSpeed)   / 100) : 0);
    ledcWrite(LEFT_MOTOR_BACKWARD_CHANNEL,  leftSpeed  < 0 ? ((((1 << RESOLUTION_BITS) - 1) * -leftSpeed)  / 100) : 0);
    ledcWrite(RIGHT_MOTOR_FORWARD_CHANNEL,  rightSpeed > 0 ? ((((1 << RESOLUTION_BITS) - 1) * rightSpeed)  / 100) : 0);
    ledcWrite(RIGHT_MOTOR_BACKWARD_CHANNEL, rightSpeed < 0 ? ((((1 << RESOLUTION_BITS) - 1) * -rightSpeed) / 100) : 0);
}

static void motorTargetSpeed(int leftSpeed, int rightSpeed) 
{
    leftTargetSpeed = leftSpeed;
    rightTargetSpeed = rightSpeed;
    //pwmAdjust = 0;
    setMotors(leftSpeed, rightSpeed);
}

void motorLoop() 
{
    static int prevLeftCount = 0;
    static int prevRightCount = 0;
    static int sum_error; 
    static int sum_error_count;
    static uint32_t prevMs = 0;
    static float pwmAdjust = 0;

    //Serial.print(motorCorrection);
    if (!motorCorrection) return;

    int currLeftCount  = leftCount;
    int currRightCount = rightCount;
    int dl = currLeftCount - prevLeftCount;
    int dr = currRightCount - prevRightCount;
    prevLeftCount = currLeftCount;
    prevRightCount = currRightCount;

    int error = abs(dl) - abs(dr);        // error > 0 means left is faster
    sum_error += error; 
    sum_error_count++;
    
    uint32_t currMs = millis();
    if ((currMs - prevMs) < 50) {
        return;
    }
    Serial.println("============");
    Serial.print("Left count: ");
    Serial.println(dl);
    Serial.print("Right count: ");
    Serial.println(dr);
    Serial.print("Error: ");
    Serial.println(error);
    Serial.print("Summed Error: ");
    Serial.println(sum_error_count);
    Serial.println("============");

    
    prevMs = currMs;
    // Adjust PWM
    pwmAdjust += KP * error;
    pwmAdjust += KP * (sum_error/sum_error_count);
    // Set new PWM
    int dir = (rightTargetSpeed >= 0) ? 1 : -1; // speedup & slowdown properly when moving in either direction
    setMotors(leftTargetSpeed, rightTargetSpeed + dir * (int)pwmAdjust);
    // Reset summed error 
    sum_error = 0;
    sum_error_count = 0;
}

void motorStop() {
    //motorCorrection = false;
    motorTargetSpeed(0, 0);
}

void motorForward(int speed) {
    motorCorrection = true;
    motorTargetSpeed(speed, speed);
}

// dir: 0 = CW, 1 = CCW
void motorSpin(int speed, bool dir) {
    motorCorrection = true;
    motorTargetSpeed(dir ? -speed:speed, dir ? speed:-speed);
}

void motorTurn(int leftSpeed, int rightSpeed) {
    motorCorrection = false;
    motorTargetSpeed(leftSpeed, rightSpeed);
}
