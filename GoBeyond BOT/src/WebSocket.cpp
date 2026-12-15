#include <Arduino.h> 
#include <WiFi.h>
#include <WebSocketsClient.h>
#include "Functions.h"
#include "esp32_secrets.h"

// Network Configuration
// Update to tufts_eecs and network password
const char* WIFI_SSID = SECRET_SSID;
const char* WIFI_PASSWORD = SECRET_PASS;
const char* SERVER_IP = "10.5.9.24";  // IP of server ESP32
const uint16_t SERVER_PORT = 80;
const char* SERVER_PATH = "/ws";
const char* CLIENT_ID = "BITBANGER124";

WebSocketsClient webSocket;
bool authenticated = false;
unsigned long lastSendTime = 0;
bool connected;

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length);

void webSocketSetup()
{
    connected = false;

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

void webSocketLoop()
{
    webSocket.loop(); // Calls webSocketEvent 
}

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length)
{
    switch (type) {
        case WStype_CONNECTED: {
            Serial.println("Connected to WebSocket server");
            // First message must be an approved ID!
            webSocket.sendTXT(CLIENT_ID);
            connected = true;
            break;
        }
        case WStype_TEXT: {
            /* Processing the message from WebSocket */
            String message;
            for (size_t i = 0; i < length; i++) {
                message += (char)payload[i];
            }
            //Serial.print("Received: ");
            //Serial.println(message);

            /* If the message has our code inside, take the last character, 
            which should be a number, and move to that state. */
            //Serial.println(message[0]);
            if (message.indexOf("DJKP") != -1) {
                Serial.print("Received DJKP: ");
                Serial.println(message);
                
                char leftSign = message[29];
                Serial.println(leftSign);
                int leftValue = (message[29 + 1] - '0') * 100
                        + (message[29 + 2] - '0') * 10
                        + (message[29 + 3] - '0');
                int leftSpeed = (leftSign == '-') ? -leftValue : leftValue;

                char rightSign = message[33];
                Serial.println(rightSign);
                int rightValue = (message[33 + 1] - '0') * 100
                        + (message[33 + 2] - '0') * 10
                        + (message[33 + 3] - '0');
                int rightSpeed = (rightSign == '-') ? -rightValue : rightValue;

                Serial.println(leftSpeed);
                Serial.println(rightSpeed);

                setMotors(leftSpeed, rightSpeed);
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


void webSocketSendCommand(const char* message)
{
    Serial.print("Transmitted: ");
    Serial.println(message);
    webSocket.sendTXT(message);
}