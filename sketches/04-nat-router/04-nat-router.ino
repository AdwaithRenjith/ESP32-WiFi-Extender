
#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"


// ==========================================
// 1. ACCESS POINT NETWORK CONFIGURATION
// ==========================================

IPAddress ap_ip(192, 168, 50, 1);
IPAddress ap_mask(255, 255, 255, 0);
IPAddress ap_leaseStart(192, 168, 50, 2);
IPAddress ap_dns(8, 8, 8, 8);


// ==========================================
// 2. SETUP
// ==========================================

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println("ESP32 NAT Wi-Fi Router");
  Serial.println("==============================");

  // Register network event handler
  Network.onEvent(onEvent);

  // Start Access Point interface
  WiFi.AP.begin();

  // Configure AP IP, gateway, subnet, DHCP lease and DNS
  WiFi.AP.config(
    ap_ip,
    ap_ip,
    ap_mask,
    ap_leaseStart,
    ap_dns
  );

  // Create Wi-Fi network
  if (!WiFi.AP.create(AP_SSID, AP_PASS)) {
    Serial.println("Failed to create Access Point!");
    return;
  }

  // Wait for AP to start
  if (!WiFi.AP.waitStatusBits(ESP_NETIF_STARTED_BIT, 5000)) {
    Serial.println("Access Point startup timeout!");
    return;
  }

  Serial.println("Access Point started!");
  Serial.print("AP IP: ");
  Serial.println(ap_ip);

  // Connect to home router
  Serial.println("Connecting to home Wi-Fi...");

  WiFi.begin(STA_SSID, STA_PASS);

}


// ==========================================
// 3. NETWORK EVENT HANDLER
// ==========================================

void onEvent(arduino_event_id_t event,
             arduino_event_info_t info) {

  switch (event) {

    // Home router assigned ESP32 an IP
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:

      Serial.println();
      Serial.println("Home Wi-Fi connected!");

      Serial.print("STA IP: ");
      Serial.println(WiFi.localIP());

      // ENABLE NAT
      Serial.println("Enabling NAPT...");

      if (WiFi.AP.enableNAPT(true)) {
        Serial.println("NAPT ENABLED!");
        Serial.println("Internet forwarding is ready.");
      } else {
        Serial.println("Failed to enable NAPT!");
      }

      break;


    // Home router disconnected
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:

      Serial.println("Home Wi-Fi disconnected!");

      WiFi.AP.enableNAPT(false);

      Serial.println("NAPT disabled.");

      break;


    // Access Point started
    case ARDUINO_EVENT_WIFI_AP_START:

      Serial.println("ESP32 Access Point is running.");

      break;


    // A device connected to ESP32
    case ARDUINO_EVENT_WIFI_AP_STACONNECTED:

      Serial.println("A device connected to ESP32!");

      break;


    // A device disconnected
    case ARDUINO_EVENT_WIFI_AP_STADISCONNECTED:

      Serial.println("A device disconnected.");

      break;


    // DHCP assigned IP to connected device
    case ARDUINO_EVENT_WIFI_AP_STAIPASSIGNED:

      Serial.print("Client received IP: ");

      Serial.println(
        IPAddress(info.wifi_ap_staipassigned.ip.addr)
      );

      break;


    default:
      break;
  }
}


// ==========================================
// 4. MAIN LOOP
// ==========================================

void loop() {
  Serial.print("Wi-Fi Channel: ");
  Serial.println(WiFi.channel());

  Serial.print("Wi-Fi PHY Mode: ");
  Serial.println(WiFi.getMode());

  Serial.print("STA RSSI: ");
  Serial.println(WiFi.RSSI());
  delay(2000);

}
