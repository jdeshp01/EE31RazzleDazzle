#pragma once

// Motor Functions
void motorSetup();
void motorLoop();

void motorStop();
void motorForward(int speed);
void motorSpin(int speed, bool dir);
void motorTurn(int leftSpeed, int rightSpeed);

// WebSocket Functions
void webSocketSetup();
void webSocketLoop();


// State Machine Functions
void stateMachineSetup();
void stateMachineLoop();
void stateMachineMoveState(int newState);
