
#include <WiFi.h>
#include "secrets.h"

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 Access Point Test");
  Serial.println("-----------------------");

  // Configure ESP32 as an Access Point
  WiFi.mode(WIFI_AP);

  // Start the access point
  bool success = WiFi.softAP(AP_SSID, AP_PASSWORD);

  if (success) {
    Serial.println("Access Point Started!");

    Serial.print("Network Name: ");
    Serial.println(AP_SSID);

    Serial.print("IP Address: ");
    Serial.println(WiFi.softAPIP());

    Serial.print("MAC Address: ");
    Serial.println(WiFi.softAPmacAddress());
  } else {
    Serial.println("Failed to start Access Point!");
  }
}

void loop() {
}
