
#include <Arduino.h>


void initializeMotor(int pin, int freq, int channel, int bits){
  ledcSetup(channel, freq, bits);
  ledcAttachPin(pin, channel);
}
void setup() {
  Serial.begin(115200);
  delay(1000);
  initializeMotor(8,1000,0,8);
  initializeMotor(9,1000,1,8);
  initializeMotor(10, 1000, 2, 8);
  initializeMotor(11, 1000, 3, 8);
  analogReadResolution(12);
  analogSetPinAttenuation(5, ADC_0db);
}

void syncMotors(){
  ledcDetachPin(10);
  ledcDetachPin(11);
  ledcAttachPin(10,0);
  ledcAttachPin(11,1);
}

void unsyncMotors(){
  ledcDetachPin(10);
  ledcDetachPin(11);
  ledcAttachPin(10,2);
  ledcAttachPin(11,3);
}

void setMotorSpeed(int speed, int channelf, int channelb, int bits){
  ledcWrite(channelb, 0);
  ledcWrite(channelf, ((1 << bits)-1)*speed/100);
}

void driveForward(int speed){
  syncMotors();
  setMotorSpeed(speed,0,1,8);
}

void driveBackward(int speed){
  syncMotors();
  setMotorSpeed(speed,1,0,8);
}

void stopMotor(){
  driveForward(0);
}

void spinright(int speed){
  unsyncMotors();
  setMotorSpeed(speed,1,0,8);
  setMotorSpeed(speed,2,3,8);

}

void spinleft(int speed){
  unsyncMotors();
  setMotorSpeed(speed,0,1,8);
  setMotorSpeed(speed,3,2,8);
}

void turn(int speed1, int speed2){//left if speed1>speed2, right if speed2<speed1
  unsyncMotors();
  setMotorSpeed(speed1,0,1,8);
  setMotorSpeed(speed2,2,3,8);
}



void loop() {
  int ambient = 110;
  driveForward(40);
  bool enable = false;
  while(true){
  delay(50);
  int x1 = analogReadMilliVolts(5);
  int x2 = analogReadMilliVolts(5);
  int x3 = analogReadMilliVolts(5);
  int x4 = analogReadMilliVolts(5);
  int x = (x1+x2+x3+x4) >> 2;
  Serial.printf("Voltage: %d\n", x);
  Serial.printf("Ambient Voltage: %d\n", ambient);
  if(x4-x1 <= 3 && x1-x4 <= 3 && !enable){
    ambient = x;
    enable = true;
    Serial.printf("Enabled!\n");
  }
  else if(x > ambient + 20 && enable){
    Serial.printf("Voltage: %d\n", x);
    Serial.printf("Ambient Voltage: %d\n", ambient);
    stopMotor();
    while(true){
    delay(1000);
    Serial.printf("STOPPED!\n");
    Serial.printf("Voltage: %d\n", x);
    Serial.printf("Ambient Voltage: %d\n", ambient);
    }
    }
  }
}

