
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#define NUM_STATES  6
#define LED_PIN     38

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
static volatile int prevState;
static volatile int currState;

void stateMachineMoveState(int newState) 
{
    if (newState >= 0 && newState < NUM_STATES) {
        prevState = currState;
        currState = newState;
    }
}

Adafruit_NeoPixel strip(1, LED_PIN, NEO_GRB + NEO_KHZ800);

void stateMachineSetup() 
{
    //pinMode(BUTTON_PIN, INPUT_PULLUP);
    //attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);
    strip.begin();
    strip.setBrightness(50);
    strip.setPixelColor(0, strip.Color(0, 0, 0));
    strip.show();

    prevState = -1;
    currState = 0;
}


void initializeMotor(int pin, int freq, int channel, int bits){
  ledcSetup(channel, freq, bits);
  ledcAttachPin(pin, channel);
}

void setup(){
  Serial.begin(115200);
  delay(1000);
  initializeMotor(3,1000,0,8);
  initializeMotor(46,1000,1,8);
  initializeMotor(10, 1000, 2, 8);
  initializeMotor(9, 1000, 3, 8);
  analogReadResolution(12);
  analogSetPinAttenuation(5, ADC_11db);
  analogSetPinAttenuation(6,ADC_11db);
  analogSetPinAttenuation(7,ADC_11db);
  analogSetPinAttenuation(4,ADC_0db);
  pinMode(42,OUTPUT);//yellow
  pinMode(41,OUTPUT);//blue
  pinMode(40,OUTPUT);//red
  bool enable = true;;
  while(enable){
    int x1 = analogReadMilliVolts(4);
    delay(1);
    int x2 = analogReadMilliVolts(4);
    delay(1);
    int x3 = analogReadMilliVolts(4);
    delay(1);
    int x4 = analogReadMilliVolts(4);
    delay(1);
    int x = (x1+x2+x3+x4) >> 2;
    Serial.printf("Reading!, ambient = %d\n", x);
    Serial.printf("diff1 = %d\n", abs(x4-x1));
    Serial.printf("diff2 = %d\n", abs(x1-x3));
    Serial.printf("diff3 = %d\n", abs(x2-x1));
    if(abs(x4-x1) <= 3 && abs(x1-x3) <= 3 && abs(x2-x1) <= 3 && x1 != 979){
      enable = false;
      for(int i = 0; i < 2000; i++){
        x1 = analogReadMilliVolts(4);
        delay(1);
        x2 = analogReadMilliVolts(4);
        delay(1);
        x3 = analogReadMilliVolts(4);
        delay(1);
        x4 = analogReadMilliVolts(4);
        delay(1);
        x = (x1+x2+x3+x4) >> 2;
        Serial.printf("Reading!, ambient = %d\n", x);
      }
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
  stateMachineSetup();
}

bool senseIR(){
  int x1 = analogReadMilliVolts(4);
  delay(1);
  int x2 = analogReadMilliVolts(4);
  delay(1);
  int x3 = analogReadMilliVolts(4);
  delay(1);
  int x4 = analogReadMilliVolts(4);
  int x = (x1+x2+x3+x4) >> 2;
  //Serial.printf("Ambient: %d\n",ambient);
  //Serial.printf("Reading: %d\n", x);
  if(x > ambient + 200){
    return true;
  }
  else{
    return false;
  }
}

void senseColor(){
  digitalWrite(42,HIGH);
  digitalWrite(41,LOW);
  digitalWrite(40,LOW);
  delay(1);
  yellowr = analogReadMilliVolts(6);
  yellowm = analogReadMilliVolts(7);
  yellowl = analogReadMilliVolts(5);
  //Serial.printf("Yellow: %d\n", yellowm);
  //delay(1);
  digitalWrite(42,LOW);
  digitalWrite(41,HIGH);
  digitalWrite(40,LOW);
  delay(1);
  bluer = analogReadMilliVolts(6);
  bluem = analogReadMilliVolts(7);
  bluel = analogReadMilliVolts(5);
  //Serial.printf("Blue: %d\n", bluem);
  //delay(1);
  digitalWrite(42,LOW);
  digitalWrite(41,LOW);
  digitalWrite(40,HIGH);
  delay(1);
  redr = analogReadMilliVolts(6);
  redm = analogReadMilliVolts(7);
  redl = analogReadMilliVolts(5);
  //delay(1);
  //Serial.printf("Red: %d\n", redm);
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
  if (redm > firstredm + 60 & bluem > firstbluem + 30){
    //Serial.printf("YELLOW DETECTED MIDDLE!\n");
    colors[1] = 2;
  }
  else if(redm > firstredm + 15 & !(yellowm > firstyellowm + 20) & !(bluem > firstbluem + 100)){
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
  else if(redl > firstredl + 150 & !(bluel > firstbluel + 800) & !(yellowl > firstyellowl + 100)){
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


void syncMotors(){
  ledcDetachPin(10);
  ledcDetachPin(9);
  ledcAttachPin(10,0);
  ledcAttachPin(9,1);
}

void unsyncMotors(){
  ledcDetachPin(10);
  ledcDetachPin(9);
  ledcAttachPin(10,2);
  ledcAttachPin(9,3);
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

void lanefollow(int color){
while(true){
if(senseIR()){
  stopMotor();
  return;
}
senseColor();
if(colors[1] == color){
    if(colors[0] == color){
      if(colors[2] == color){
        driveForward(40);
      }
      else{
        turn(30,70);
      }
    }
    else if(colors[2] == color){
      turn(70,30);
    }
    else{
      driveForward(40);
    }
  }
  else if(colors[2] == color){
    turn(90,30);
  }
  else if(colors[0] == color){
    turn(30,90);
  }
  else if(colors[0] != 0 or colors[1] != 0 or colors[2] != 0){
    driveForward(30);
  }
  else{
    stopMotor();
  }
}
}

void turnright90(){
  spinleft(50);
  delay(520);
  stopMotor();
}

void stateMachineLoop() 
{
    switch (currState) {
        case 0: { // Moves forward until hits a wall, switch to next state after

            if (currState != prevState) {

                strip.setPixelColor(0, strip.Color(255, 0, 0));
                strip.show();
                prevState = currState;

                driveForward(60);
            }
            if (senseIR()){
              stopMotor();
              turnright90();
              turnright90();
              stopMotor();
              stateMachineMoveState(1);
            }
            break;
        }

        case 1: { // 

            if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 255, 0));
                strip.show();

                driveForward(30);
            }

            senseColor();
            if(colors[1] == 1){
              delay(500);
              stopMotor();
              turnright90();//turnleft90
              turnright90();
              turnright90();
              stopMotor();
              stateMachineMoveState(2);
            }

            break;
        }

        case 2: {// Step 3

             if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(255, 255, 0));
                strip.show();

            }

            lanefollow(1);
            turnright90();
            stateMachineMoveState(3);

            break;
        }

        case 3: { // Step 4, move to yellow lane

            if (currState != prevState) {
                prevState = currState;

                strip.setPixelColor(0, strip.Color(0, 255, 0));
                strip.show();
                driveForward(40);
            }
            senseColor();
            if(colors[0] == 2 && colors[1] == 2 && colors[2] == 2){
              delay(500);
              stopMotor();
              turnright90();
              stopMotor();
              stateMachineMoveState(4);
            }
            

            break;
        }
        case 4: {//Step 5, follow yellow lane
          if (currState != prevState) {
                strip.setPixelColor(0, strip.Color(0, 0, 255));
                strip.show();
                prevState = currState;
              }
          lanefollow(2);
          turnright90();
          turnright90();
          turnright90();
          stopMotor();
          stateMachineMoveState(5);
          break;
        }
        case 5: {//Step 5, drive forward until wall, then stop permanently
          if (currState != prevState) {
                 strip.setPixelColor(0, strip.Color(75, 0, 130));
                 strip.show();
                 prevState = currState;
                 driveForward(60);
             }
             if(senseIR()){
              stopMotor();
             }
             break;
        }

        default:
            break;
    }
}

void printColors(){
  Serial.printf("SENSE\n");
  if(colors[0] == 1){
    Serial.printf("RED DETECTED LEFT!\n");
  }
  else if(colors[0] == 2){
    Serial.printf("YELLOW DETECTED LEFT!\n");
  }
  else if(colors[0] == 3){
    Serial.printf("BLUE DETECTED LEFT!\n");
  }
  if(colors[1] == 1){
    Serial.printf("RED DETECTED MIDDLE!\n");
  }
  else if(colors[1] == 2){
    Serial.printf("YELLOW DETECTED MIDDLE!\n");
  }
  else if(colors[1] == 3){
    Serial.printf("BLUE DETECTED MIDDLE!\n");
  }
  if(colors[2] == 1){
    Serial.printf("RED DETECTED RIGHT!\n");
  }
  else if(colors[2] == 2){
    Serial.printf("YELLOW DETECTED RIGHT!\n");
  }
  else if(colors[2] == 3){
    Serial.printf("BLUE DETECTED RIGHT!\n");
  }
}

void loop(){
  stateMachineLoop();
}

