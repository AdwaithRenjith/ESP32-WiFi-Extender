#include <WiFi.h>
#include "secrets.h"

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 AP + STA Test");
  Serial.println("-------------------");

  // Enable both Wi-Fi interfaces
  WiFi.mode(WIFI_AP_STA);

  // Connect to existing Wi-Fi
  Serial.println("Connecting to home Wi-Fi...");
  WiFi.begin(STA_SSID, STA_PASSWORD);

  // Start ESP32 access point
  bool ap_success = WiFi.softAP(AP_SSID, AP_PASSWORD);

  if (ap_success) {
    Serial.println("Access Point started!");
  } else {
    Serial.println("Access Point failed!");
  }

  // Wait for home Wi-Fi connection
  int attempts = 0;

  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connected to home Wi-Fi!");
  } else {
    Serial.println("Home Wi-Fi connection failed!");
  }

  // Display both interface details
  Serial.println();
  Serial.println("=== STATION INTERFACE ===");

  Serial.print("Connected: ");
  Serial.println(WiFi.status() == WL_CONNECTED ? "Yes" : "No");

  Serial.print("STA IP: ");
  Serial.println(WiFi.localIP());

  Serial.println();
  Serial.println("=== ACCESS POINT INTERFACE ===");

  Serial.print("AP SSID: ");
  Serial.println(AP_SSID);

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  Serial.println();
  Serial.println("ESP32 is running in AP + STA mode!");
}

void loop() {
}
