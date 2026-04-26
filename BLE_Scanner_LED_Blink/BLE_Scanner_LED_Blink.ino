#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

#include "secrets.h"

#define MY_LED 2      // blue LED
int scanTime = 2;     // scan every 2 seconds
BLEScan* pBLEScan;
int found = 0;

// device MAC address
String targetAddress = DEVICE_MAC; 

class MyAdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice advertisedDevice) {
      String foundAddress = advertisedDevice.getAddress().toString().c_str();
      int rssi = advertisedDevice.getRSSI();

      // print every device found
      Serial.printf("%s |  %d", foundAddress.c_str(), rssi);

      // check if target device
      if (foundAddress == targetAddress) {
        // map -90 -> 0 (off) and -40 -> 255 (bright)
        int brightness = map(rssi, -90, -40, 0, 255);
        brightness = constrain(brightness, 0, 255);
        
        analogWrite(MY_LED, brightness);
        Serial.printf(" >>> TARGET");
        found = 1;
      }
      Serial.printf("\n");
    }
};

void setup() {
  Serial.begin(115200);
  pinMode(MY_LED, OUTPUT);
  
  BLEDevice::init("");
  pBLEScan = BLEDevice::getScan(); 
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
  pBLEScan->setActiveScan(true); 
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99); 
}

void loop() {
  found = 0;
  BLEScanResults *foundDevices = pBLEScan->start(scanTime, false);

  // clear the LED if not found
  if (found == 0) {
    analogWrite(MY_LED, 0); 
  }

  Serial.println("--- scan complete ---");
  pBLEScan->clearResults();   // delete results from BLEScan buffer to release memory
  delay(0);
}