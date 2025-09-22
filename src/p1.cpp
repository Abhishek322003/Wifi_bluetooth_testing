// #include <BluetoothSerial.h>
// #include <WiFi.h>
// #include <WebServer.h>
// #include <Arduino.h>
// #include "esp_bt_device.h"

// BluetoothSerial SerialBT;

// #define LED_PIN 2   // LED pin

// // Wi-Fi Access Point credentials
// const char* ssid = "ESP32_AP";     
// const char* password = "12345678";

// WebServer server(80);   // Web server on port 80

// // ===== Web server handlers =====
// void handleRoot() {
//   String html = "<h1>ESP32 LED Control</h1>"
//                 "<button onclick=\"location.href='/on'\">LED ON</button><br><br>"
//                 "<button onclick=\"location.href='/off'\">LED OFF</button>";
//   server.send(200, "text/html", html);
// }

// void handleLedOn() {
//   digitalWrite(LED_PIN, HIGH);
//   server.send(200, "text/html", "<h1>LED is ON</h1><a href='/'>Go Back</a>");
// }

// void handleLedOff() {
//   digitalWrite(LED_PIN, LOW);
//   server.send(200, "text/html", "<h1>LED is OFF</h1><a href='/'>Go Back</a>");
// }

// void setup() {
//   Serial.begin(115200);
//   pinMode(LED_PIN, OUTPUT);
//   digitalWrite(LED_PIN, LOW);

//   // ===== Bluetooth setup =====
//   SerialBT.begin("LED_Indicator");
//   Serial.println("Bluetooth SPP started");
//   const uint8_t* mac = esp_bt_dev_get_address();
//   Serial.printf("BT MAC Address: %02X:%02X:%02X:%02X:%02X:%02X\n",
//                 mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

//   // ===== Wi-Fi Access Point setup =====
//   WiFi.softAP(ssid, password);
//   Serial.println("ESP32 Access Point Started");
//   Serial.print("IP Address: ");
//   Serial.println(WiFi.softAPIP());

//   // ===== Start web server =====
//   server.on("/", handleRoot);
//   server.on("/on", handleLedOn);
//   server.on("/off", handleLedOff);
//   server.begin();
//   Serial.println("Web server started");
// }

// void loop() {
//   // ===== Bluetooth handling =====
//   if (SerialBT.available()) {
//     String msg = SerialBT.readStringUntil('\n');
//     msg.trim();
//     Serial.println("Received via BT: " + msg);

//     if (msg.equalsIgnoreCase("ON")) {
//       digitalWrite(LED_PIN, HIGH);
//       SerialBT.println("LED ON");
//     } else if (msg.equalsIgnoreCase("OFF")) {
//       digitalWrite(LED_PIN, LOW);
//       SerialBT.println("LED OFF");
//     } else {
//       SerialBT.println("Unknown command: " + msg);
//     }
//   }

//   // ===== Web server handling =====
//   server.handleClient();
// }
