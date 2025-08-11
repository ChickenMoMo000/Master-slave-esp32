#include <WiFi.h>
#include <ESPmDNS.h>
#include "Decryptor.h" 

const char* ssid = "";
const char* password = "muktinath@krishi##";
WiFiServer server(1234); 

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500); 
    Serial.print(".");
  }

  Serial.println("\nConnected as Server!");
  Serial.print("IP: "); 
  Serial.println(WiFi.localIP());

  if (!MDNS.begin("worldfuck")) {
    Serial.println("Error starting mDNS");
    return;
  }
  Serial.println("mDNS responder started: worldfuck.local");

  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    Serial.println("Client Connected");

    while (client.connected()) {
      if (client.available()) {
        String encryptedMessage = client.readStringUntil('\n');  
        Serial.print("Encrypted Message: ");
        Serial.println(encryptedMessage);  

        String decryptedMessage = decryptMessage(encryptedMessage);
        Serial.print("Decrypted Message: ");
        Serial.println(decryptedMessage); 
      }
    }

    client.stop();
    Serial.println("Client Disconnected");
  }
}
