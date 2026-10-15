#include <Arduino.h> 
#include <WiFi.h>
#include <WebSocketsClient.h>
#include "esp32_secrets.h"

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
void stateMachineMoveState(int newState);

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);

void webSocketSetup()
{
    //Serial.begin(115200);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("Wi-Fi connected");

    webSocket.begin(SERVER_IP, SERVER_PORT, SERVER_PATH);
    webSocket.onEvent(webSocketEvent);
    webSocket.setReconnectInterval(5000);
    webSocket.enableHeartbeat(15000, 3000, 2);
}

int count = 0; // Temp
void webSocketLoop()
{
    webSocket.loop(); // Calls webSocketEvent 

    /* Temporary WebSocket message pushing. */
    count = count % 7;
    if (authenticated && ((millis() - lastSendTime) >= 5000)) 
    {
        lastSendTime = millis();

        char myMessage[6];
        myMessage[0] = 'D';
        myMessage[1] = 'J';
        myMessage[2] = 'K';
        myMessage[3] = 'P';

        myMessage[4] = '0' + count;
        myMessage[5] = '\0';

        Serial.print("Transmitted: ");
        Serial.println(myMessage);
        webSocket.sendTXT(myMessage);

        count++;
    }
}

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length)
{
    switch (type) {
        case WStype_CONNECTED: {
        Serial.println("Connected to WebSocket server");
        // First message must be an approved ID!
        webSocket.sendTXT(CLIENT_ID);
        break;
        }
        case WStype_TEXT: {
            /* Processing the message from WebSocket */
            String message;
            for (size_t i = 0; i < length; i++) {
                message += (char)payload[i];
            }
            // Serial.print("Received: ");
            // Serial.println(message);

            /* If the message has our code inside, take the last character, 
            which should be a number, and move to that state. */
            //Serial.println(message[0]);
            if (message.indexOf("DJKP") != -1) {
                Serial.print("Received: ");
                Serial.println(message);

                char c = message[message.length()-3];

                if (c >= '0' && c <= '6') {
                    int value = c - 48;
                    stateMachineMoveState(value);
                }
            }

            /* Other messages */
            if (message.indexOf("\"authenticated\"") >= 0 && message.indexOf("\"ok\"") >= 0) {
                authenticated = true;
                Serial.println("Client authenticated");
            }
            if (message.indexOf("\"error\"") >= 0) {
                authenticated = false;
                Serial.println("Authentication failed");
            }

            break;
        }
        case WStype_DISCONNECTED: {
            authenticated = false;
            Serial.println("Disconnected");
            break;
        }
        case WStype_ERROR: {
            Serial.println("WebSocket error");
            break;
        }
        default:
        break;
    }
}

void webSocketSendCommand(int state) 
{
    char myMessage[6];
    myMessage[0] = 'D';
    myMessage[1] = 'J';
    myMessage[2] = 'K';
    myMessage[3] = 'P';

    myMessage[4] = '0' + state;
    myMessage[5] = '\0';

    Serial.print("Transmitted: ");
    Serial.println(myMessage);
    webSocket.sendTXT(myMessage);
}