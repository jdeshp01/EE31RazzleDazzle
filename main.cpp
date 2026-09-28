#include <Arduino.h>

//Used for measuring ambient light, not tested yet.
static int ambient;

void initializeIR(){
  ambient = analogReadMilliVolts(4);
  Serial.printf("Ambient Voltage: %d\n", ambient);
}

//initializes motor
void initializeMotor(int pin, int freq, int channel, int bits){
  ledcSetup(channel, freq, bits);
  ledcAttachPin(pin, channel);
}

//initializes the two motors as well as the ADC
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


//puts the motors on the same PWM channel for synchronous operation
void syncMotors(){
  ledcDetachPin(10);
  ledcDetachPin(11);
  ledcAttachPin(10,0);
  ledcAttachPin(11,1);
}

//puts the motors on their separate PWM channels for asynchronous operation
void unsyncMotors(){
  ledcDetachPin(10);
  ledcDetachPin(11);
  ledcAttachPin(10,2);
  ledcAttachPin(11,3);
}

//sets motor speed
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
  /*delay(1000);
  spinleft(50);
  delay(1000);
  spinright(50);
  delay(1000);
  turn(50,30);
  delay(1000);
  turn(30,50);
  delay(1000);
  stopMotor();
  delay(1000);
  driveBackward(50);
  delay(1000);
  driveForward(50);
  delay(200);
  stopMotor();*/
  ambient = 110;
  driveForward(40);
  int count = 0;
  bool enable = false;
  while(true){
  delay(50);
  int x1 = analogReadMilliVolts(5);
  int x2 = analogReadMilliVolts(5);
  int x3 = analogReadMilliVolts(5);
  int x4 = analogReadMilliVolts(5);
  int x = (x1+x2+x3+x4) >> 2; //digital LPF
  Serial.printf("Voltage: %d\n", x);
  if(x < 120 & !enable){
    enable = true;
    Serial.printf("Enabled!\n");
    delay(100)//not tested, but I need to check the ambient light levels
    initializeIR();//when the ADC starts up, it starts in the mid-range values and then eventually comes back down, not sure why
  }
  if(x > ambient + 20 & enable){ //tested when hardcoded, not for ambient
    Serial.printf("Voltage: %d\n", x);
      stopMotor();
  }
  }
}

