# ESP-32 Playground

This is a collection of quick mini projects to try out the ESP-32 board.

## Table of Contents

1. [WiFi Quiz](#wifi-quiz)
2. [BLE Scanner LED Blink](#ble-scanner-led-blink)


## WiFi Quiz

Exploring onborad WiFi and a captive portal.

Creates a small WiFi network and forwards any device that connects to a simple HTML quiz (as a captive portal). Lists user that connect and the respective completed quiz score. The captive portal does not always work depending on the OS and device. Users can also head to http://198.162.4.1 instead once connected to the WiFi.

*Windows device with an internet connection from another source (such as ethernet) may fail to open the captive portal due to how Windows handles captive portals.   

### Devices Tested
   
| Device | OS | Connects | Opens Quiz |
| ---- | ---- | ---- | ---- |
| Phone | Android 14 | ✅ | ✅ |
| Phone | Android 13 | ✅ | ✅ |
| Laptop | Windows 11 | ✅ | ✅ |
| Desktop | Windows 10 | ✅ | ✅ |

*no iOS devices tested.

### Features
- Local WiFi network
- Captive portal
- HTML quiz
- Results

### Sample Output
```
192.168.4.2 connected
192.168.4.2 scored 4/5
192.168.4.4 connected
192.168.4.4 scored 0/5
```

<style>
button{padding:10px 20px;font-size:16px}
</style>

<h3>Quiz Example</h3>

<form>
<div>1. Animal that sleeps the most?<br>
<input type=radio name=q1 value=0>Sloth<br>
<input type=radio name=q1 value=1>Koala<br>
<input type=radio name=q1 value=0>Armadillo<br>
<input type=radio name=q1 value=0>Opossum
</div><br>

<button type=button onclick="s()">Submit</button>

## BLE Scanner LED Blink

Explore BLE capability and onboard LED control.

Scans blutooth devices nearby, identifies them by the strength of their signal and prints the list of devices by MAC address out in order of strength. If the MAC address of one of the devices matches the target MAC address, the device is identified in the list and the onboard ESP-32 Blue LED turns on, with the brightness representing the signal strength. Repeats scan every second and the target MAC is hidden.

### Features
- Scan nearby BLE devices
- List in order of strength
- Identify target by MAC address
- Turn on LED by signal strength of target device

### Sample Output
```
--- scan complete ---
3a:7f:92:c1:4b:8e |  -43
d4:1c:6a:9e:02:f7 |  -57 >>> TARGET
8b:55:e0:3d:ac:71 |  -67
a2:4d:7c:91:be:63 |  -70
5f:e8:12:aa:09:d4 |  -87
```
🔵 BLUE LED on quite bright, device is near.

```
--- scan complete ---
3a:7f:92:c1:4b:8e |  -46
8b:55:e0:3d:ac:71 |  -66
a2:4d:7c:91:be:63 |  -67
5f:e8:12:aa:09:d4 |  -88
```
⚫ BLUE LED off, device not nearby.