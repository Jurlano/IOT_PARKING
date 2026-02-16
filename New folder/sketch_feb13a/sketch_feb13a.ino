#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>

const char* ssid = "EXPLORE";         // Ibutang imong WiFi SSID
const char* password = "123456789"; // Ibutang imong WiFi password

const String mockApiUrl = "https://698d3f03b79d1c928ed4ccbd.mockapi.io/parking"; // Correct endpoint
const int irPin = D5; // IR sensor pin

BearSSL::WiFiClientSecure client;
int lastIrStatus = -1; // Track last IR status

void setup() {
  Serial.begin(115200);
  pinMode(irPin, INPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");

  client.setInsecure(); // Ignore SSL certificate
}

void loop() {
  int irStatus = digitalRead(irPin);
  Serial.println("IR Status: " + String(irStatus));

  // Send only if status changed
  if(irStatus != lastIrStatus && WiFi.status() == WL_CONNECTED){
    HTTPClient http;

    // JSON data as string
    String jsonData = "{\"status\": \"" + String(irStatus) + "\"}";

    http.begin(client, mockApiUrl);
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST(jsonData);

    if(httpResponseCode > 0){
      String response = http.getString();
      Serial.println("POST Response: " + response);
    } else {
      Serial.println("Error sending POST: " + String(httpResponseCode));
    }

    http.end();
    lastIrStatus = irStatus;
  }

  delay(500); // Check every 0.5 seconds
}
