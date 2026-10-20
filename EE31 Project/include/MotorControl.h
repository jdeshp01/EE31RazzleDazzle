#pragma once

void motorSetup();
void motorLoop();

void motorStop();
void motorForward(int speed);
void motorSpin(int speed, bool dir);
void motorTurn(int leftSpeed, int rightSpeed);