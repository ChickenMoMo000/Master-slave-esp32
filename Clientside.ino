#include <WiFi.h>
#include "Encryptor.h"

const char* ssid = "ramaraut_2.4_2";
const char* password = "2076SAIRA";
const char* serverHost = "worldfuck.local"; // use domain
const uint16_t port = 1234;

WiFiClient client;
String input = "";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }

  Serial.println("\nConnected as Client");

  if (client.connect(serverHost, port)) {
    Serial.println("Connected to server");
  } else {
    Serial.println("Connection to server failed");
  }
}

void loop() {
  if (Serial.available() > 0) {
    input = Serial.readStringUntil('\n');
    input.trim();

    String encrypted = encryptMessage(input);
    Serial.print("Encrypted: ");
    Serial.println(encrypted);
    
    if (client.connected()) {
      client.println(encrypted);  // Send encrypted data
    } else {
      Serial.println("Client disconnected");
    }
  }
}
