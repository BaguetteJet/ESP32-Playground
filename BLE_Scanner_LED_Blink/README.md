# BLE Scanner LED Blink

Explore BLE capability and onboard LED control.

Scans blutooth devices nearby, identifies them by the strength of their signal and prints the list of devices by MAC address out in order of strength. If the MAC address of one of the devices matches the target MAC address, the device is identified in the list and the onboard ESP-32 Blue LED turns on, with the brightness representing the signal strength. Repeats scan every second and the target MAC is hidden.

## Features
- Scan nearby BLE devices
- List in order of strength
- Identify target by MAC address
- Turn on LED by signal strength of target device

## Sample Output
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
