# WiFi Quiz

Exploring onborad WiFi and a captive portal.

Creates a small WiFi network and forwards any device that connects to a simple HTML quiz (as a captive portal). Lists user that connect and the respective completed quiz score. The captive portal does not always work depending on the OS and device. Users can also head to http://198.162.4.1 instead once connected to the WiFi.

*Windows device with an internet connection from another source (such as ethernet) may fail to open the captive portal due to how Windows handles captive portals.   

## Devices Tested
   
| Device | OS | Connects | Opens Quiz |
| ---- | ---- | ---- | ---- |
| Phone | Android 14 | ✅ | ✅ |
| Phone | Android 13 | ✅ | ✅ |
| Laptop | Windows 11 | ✅ | ✅ |
| Desktop | Windows 10 | ✅ | ✅ |

*no iOS devices tested.

## Features
- Local WiFi network
- Captive portal
- HTML quiz
- Results

## Sample Output
```
192.168.4.2 connected
192.168.4.2 scored 4/5
192.168.4.4 connected
192.168.4.4 scored 0/5
```

<style>
button{padding:10px 20px;font-size:16px}
</style>

<h2>Quiz Example</h2>

<form>
<div>1. Animal that sleeps the most?<br>
<input type=radio name=q1 value=0>Sloth<br>
<input type=radio name=q1 value=1>Koala<br>
<input type=radio name=q1 value=0>Armadillo<br>
<input type=radio name=q1 value=0>Opossum
</div><br>

<button type=button onclick="s()">Submit</button>

