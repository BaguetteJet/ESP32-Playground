// List blutooth devices by MAC and strength. If specific MAC found, turn on LED based on signal strength.
+
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <vector>
#include <algorithm>

#define MY_LED 2      // blue LED
int scanTime = 1;     // scan every 2 seconds
BLEScan* pBLEScan;

// device MAC address
#include "secrets.h"
String targetAddress = DEVICE_MAC; 

// comparison function to sort by strength
bool compareRSSI(BLEAdvertisedDevice a, BLEAdvertisedDevice b) {
  return a.getRSSI() > b.getRSSI();
}

void setup() {
  Serial.begin(115200);
  pinMode(MY_LED, OUTPUT);
  
  BLEDevice::init("");
  pBLEScan = BLEDevice::getScan(); 
  pBLEScan->setActiveScan(true); 
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99); 
}

void loop() {
  BLEScanResults *foundDevices = pBLEScan->start(scanTime, false);
  int count = foundDevices->getCount();
  bool targetFound = false;

  // move found devices to a vector for sorting
  std::vector<BLEAdvertisedDevice> deviceList;
  for (int i = 0; i < count; i++) {
    deviceList.push_back(foundDevices->getDevice(i));
  }

  // sort devices strongest to weakest
  std::sort(deviceList.begin(), deviceList.end(), compareRSSI);

  // print sorted list and handle LED
  for (auto d : deviceList) {
    String addr = d.getAddress().toString().c_str();
    int rssi = d.getRSSI();
    
    Serial.printf("%s |  %d", addr.c_str(), rssi);

    // check if target device
    if (addr == targetAddress) {
      targetFound = true;
      // map -90 -> 0 (off) and -40 -> 255 (bright)
      int brightness = constrain(map(rssi, -90, -40, 0, 255), 0, 255);
      analogWrite(MY_LED, brightness);
      Serial.printf(" >>> TARGET");
    }
    Serial.printf("\n");
  }

  // clear the LED if not found
  if (!targetFound) {
    analogWrite(MY_LED, 0); 
  }
  pBLEScan->clearResults();   // delete results from BLEScan buffer to release memory
  Serial.println("--- scan complete ---");
}