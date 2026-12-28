#include <WiFi.h>
#include "secrets.h"

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 Wi-Fi Station Test");
  Serial.println("------------------------");

  // Set ESP32 to Wi-Fi Station mode
  WiFi.mode(WIFI_STA);

  // Connect to the router
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(STA_SSID, STA_PASSWORD);

  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected!");

  // Display network information
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  Serial.print("MAC Address: ");
  Serial.println(WiFi.macAddress());

  Serial.print("Signal Strength (RSSI): ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");
}

void loop() {
  // Nothing to do yet
}
