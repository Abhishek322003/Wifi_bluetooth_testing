#include <BLEDevice.h>

#include <BLEUtils.h>

#include <BLEServer.h>

#include <BLE2902.h>

#include <WiFi.h>

#include <Arduino.h>
 
#define LED_PIN 2  // Built-in LED
 
// UUIDs

#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"

#define WIFI_CRED_UUID      "12345678-4321-4321-4321-abcdef123456"

#define WIFI_STATUS_UUID    "87654321-4321-4321-4321-abcdef654321"
 
BLEServer* pServer = nullptr;

BLECharacteristic* wifiCharacteristic = nullptr;

BLECharacteristic* wifiStatusCharacteristic = nullptr;
 
bool deviceConnected = false;

unsigned long lastBlink = 0;

bool ledState = false;
 
String wifiSSID = "";

String wifiPassword = "";
 
// --- Server Callbacks ---

class MyServerCallbacks : public BLEServerCallbacks {

  void onConnect(BLEServer* pServer) override {

    deviceConnected = true;

    digitalWrite(LED_PIN, HIGH);

    Serial.println("✅ Device connected");

  }

  void onDisconnect(BLEServer* pServer) override {

    deviceConnected = false;

    digitalWrite(LED_PIN, LOW);

    Serial.println("❌ Device disconnected");

    pServer->startAdvertising();

    Serial.println("🔄 Restarted advertising");

  }

};
 
// --- Wi-Fi Characteristic Callbacks ---

class WiFiCallbacks : public BLECharacteristicCallbacks {

  void onWrite(BLECharacteristic* pCharacteristic) override {

    std::string value = pCharacteristic->getValue();

    if (value.length() > 0) {

      String creds(value.c_str());

      int sep = creds.indexOf(',');

      if (sep != -1) {

        wifiSSID = creds.substring(0, sep);

        wifiPassword = creds.substring(sep + 1);
 
        // Trim extra spaces

        wifiSSID.trim();

        wifiPassword.trim();
 
        Serial.println("🔑 Received Wi-Fi credentials:");

        Serial.println("SSID: '" + wifiSSID + "'");

        Serial.println("Password: '" + wifiPassword + "'");
 
        // Start connecting

        WiFi.disconnect(true); // Disconnect any previous connection

        WiFi.mode(WIFI_STA);

        WiFi.begin(wifiSSID.c_str(), wifiPassword.c_str());
 
        Serial.print("📶 Connecting to Wi-Fi");

        int counter = 0;

        while (WiFi.status() != WL_CONNECTED && counter < 60) { // 30 sec timeout

          delay(500);

          Serial.print(".");

          counter++;

        }
 
        if (WiFi.status() == WL_CONNECTED) {

          String successMsg = "CONNECTED:" + WiFi.localIP().toString();

          Serial.println("\n✅ Wi-Fi Connected! " + successMsg);
 
          if (wifiStatusCharacteristic != nullptr) {

            wifiStatusCharacteristic->setValue(successMsg.c_str());

            wifiStatusCharacteristic->notify();

          }

        } else {

          Serial.println("\n❌ Wi-Fi Connection Failed!");

          if (wifiStatusCharacteristic != nullptr) {

            wifiStatusCharacteristic->setValue("FAILED");

            wifiStatusCharacteristic->notify();

          }

        }

      } else {

        Serial.println("❌ Invalid format! Use SSID,PASSWORD");

      }

    }

  }

};
 
void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
 
  BLEDevice::init("ESP32_BLE");

  pServer = BLEDevice::createServer();

  pServer->setCallbacks(new MyServerCallbacks());
 
  BLEService* pService = pServer->createService(SERVICE_UUID);
 
  // Writable Wi-Fi characteristic

  wifiCharacteristic = pService->createCharacteristic(

      WIFI_CRED_UUID,

      BLECharacteristic::PROPERTY_WRITE

  );

  wifiCharacteristic->setCallbacks(new WiFiCallbacks());
 
  // Notifiable status characteristic

  wifiStatusCharacteristic = pService->createCharacteristic(

      WIFI_STATUS_UUID,

      BLECharacteristic::PROPERTY_NOTIFY

  );

  wifiStatusCharacteristic->addDescriptor(new BLE2902());
 
  pService->start();
 
  pServer->getAdvertising()->addServiceUUID(SERVICE_UUID);

  pServer->getAdvertising()->start();

  Serial.println("🚀 BLE Advertising started");

}
 
void loop() {

  // Blink LED if not connected to phone

  if (!deviceConnected) {

    if (millis() - lastBlink > 500) {

      lastBlink = millis();

      ledState = !ledState;

      digitalWrite(LED_PIN, ledState);

    }

  }

}

 