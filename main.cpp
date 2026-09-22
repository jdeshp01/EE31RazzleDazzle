
#include <Arduino.h>

//function to initialize PWM to the motor, choose channel, pin and number of bits
void initializeMotor(int pin, int freq, int channel, int bits){
  ledcSetup(channel, freq, bits);
  ledcAttachPin(pin, channel);
}
//setup file, initializes the forward and backward channels
void setup() {
  Serial.begin(115200);
  delay(1000);
  initializeMotor(8,1000,0,8);//forward motor pin 8 on channel 0, 1kHz with 8 bits
  initializeMotor(9,1000,1,8);//backward motor pin 9 on channel 1, 1kHz with 8 bits
}

//sets motor duty cycle, takes in forward and backward channels as well as number of bits
void setMotorSpeed(int speed, int channelf, int channelb, int bits){
  ledcWrite(channelb, 0);//set backward to zero to avoid shorting
  ledcWrite(channelf, ((1 << bits)-1)*speed/100);//set duty cycle
}
//stops motor
void stopMotor(int channelf, int channelb, int bits){
  ledcWrite(channelb, 0);//set to zero
  ledcWrite(channelf, 0);//set to zero
}
//loop tests if motor works
void loop() {
  setMotorSpeed(30,0,1,8);//go forward at 30% speed
  delay(5000);
  setMotorSpeed(30,1,0,8);//go backward at 30% speed
  delay(5000);
}
//Websocket code, currently doesn't work
/*#include <WiFi.h>
#include <WebSocketsClient.h>

#include <esp32_secrets.h>

// Network Configuration
// Update to tufts_eecs and network password
const char* WIFI_SSID = SECRET_SSID;
const char* WIFI_PASSWORD = SECRET_PASS;

const char* SERVER_IP = "10.5.9.24";  // IP of server ESP32
const uint16_t SERVER_PORT = 80;
const char* SERVER_PATH = "/ws";

const char* CLIENT_ID = "DJKP12345678";

WebSocketsClient webSocket;

bool authenticated = false;
unsigned long lastSendTime = 0;

void webSocketEvent(
  WStype_t type,
  uint8_t* payload,
  size_t length
) {
  switch (type) {
    case WStype_CONNECTED:
      Serial.println("Connected to WebSocket server");

      // First message must be an approved ID!
      webSocket.sendTXT(CLIENT_ID);
      break;

    case WStype_TEXT: {
      String message;

      for (size_t i = 0; i < length; i++) {
        message += (char)payload[i];
      }

      Serial.print("Received: ");
      Serial.println(message);

      if (message.indexOf("\"authenticated\"") >= 0 &&
          message.indexOf("\"ok\"") >= 0) {
        authenticated = true;
        Serial.println("Client authenticated");
      }

      if (message.indexOf("\"error\"") >= 0) {
        authenticated = false;
        Serial.println("Authentication failed");
      }

      break;
    }

    case WStype_DISCONNECTED:
      authenticated = false;
      Serial.println("Disconnected");
      break;

    case WStype_ERROR:
      Serial.println("WebSocket error");
      break;

    default:
      break;
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected");

  webSocket.begin(
    SERVER_IP,
    SERVER_PORT,
    SERVER_PATH
  );

  webSocket.onEvent(webSocketEvent);
  webSocket.setReconnectInterval(5000);
  webSocket.enableHeartbeat(15000, 3000, 2);
}

void loop() {
  webSocket.loop();

  if (authenticated &&
      millis() - lastSendTime >= 5000) {
    lastSendTime = millis();
    // what do you want to send?
    char* myMessage = "???";
    webSocket.sendTXT(
      myMessage
    );
  }
}*/
