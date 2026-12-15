#pragma once

// Motor Functions
void motorSetup();
void motorLoop();

void motorStop();
void motorForward(int speed);
void motorSpin(int speed, bool dir);
void motorTurn(int leftSpeed, int rightSpeed);
void setMotors(int leftSpeed, int rightSpeed);

// WebSocket Functions
void webSocketSetup();
void webSocketLoop();
void webSocketSendCommand(const char* message);


// State Machine Functions
void stateMachineSetup();
void stateMachineLoop1();
void stateMachineLoop2();
void stateMachineMoveState(int newState);

// IR Sensor & Color Sensor Functions
void sensorSetup();
void sensorLoop();
bool senseIR();
void senseColor();
bool sensorFindColor(int color);
void sensorFollowColor(int x);
