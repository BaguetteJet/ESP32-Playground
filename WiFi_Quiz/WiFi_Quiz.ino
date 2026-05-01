#include <WiFi.h>
#include <DNSServer.h>
#include <WebServer.h>

const byte DNS_PORT = 53;
IPAddress apIP(192, 168, 4, 1);
DNSServer dnsServer;
WebServer server(80);

// HTML body
const char* HTML = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>
body{font-family:sans-serif;padding:20px;max-width:600px;margin:auto}
q{display:block;margin:20px 0}
button{padding:10px 20px;font-size:16px}
</style>
</head>
<body>
<h2>Quiz</h2>

<form id="f">
<div>1. Animal that sleeps the most?<br>
<input type=radio name=q1 value=0>Sloth<br>
<input type=radio name=q1 value=1>Koala<br>
<input type=radio name=q1 value=0>Armadillo<br>
<input type=radio name=q1 value=0>Opossum
</div><br>

<div>2. Largest KFC consumer?<br>
<input type=radio name=q2 value=0>USA<br>
<input type=radio name=q2 value=1>China<br>
<input type=radio name=q2 value=0>Japan<br>
<input type=radio name=q2 value=0>India
</div><br>

<div>3. Planet wih the longest day?<br>
<input type=radio name=q3 value=0>Jupiter<br>
<input type=radio name=q3 value=0>Mars<br>
<input type=radio name=q3 value=0>Earth<br>
<input type=radio name=q3 value=1>Venus
</div><br>

<div>4. 哪些旅游景点游客最多？<br>
<input type=radio name=q4 value=1>长城<br>
<input type=radio name=q4 value=0>金字塔<br>
<input type=radio name=q4 value=0>埃菲尔铁塔<br>
<input type=radio name=q4 value=0>大本钟
</div><br>

<div>5. f(x)=xˣ for x>0, what is f'(x)?<br>
<input type=radio name=q5 value=1>1<br>
<input type=radio name=q5 value=0>0<br>
<input type=radio name=q5 value=0>e<br>
<input type=radio name=q5 value=0>2
</div><br>

<button type=button onclick="s()">Submit</button>
</form>

<p id="r"></p>

<script>
function s(){
 let t=0;
 new FormData(f).forEach(v=>t+=+v);
 f.style.display="none";
 r.innerText="Score: "+t+"/5"+(t==0?" how so bad...":"")+(t==5?" WELL DONE!!!":"");
 fetch("/score?v="+t);
}
</script>
</body>
)rawliteral";

void handleRoot() {
  Serial.println(server.client().remoteIP().toString()+" connected");
  server.send(200, "text/html", HTML);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  WiFi.softAP("join to play quiz");

  dnsServer.start(DNS_PORT, "*", apIP);
  
  // ignore favicon
  server.on("/favicon.ico", []() { server.send(204); });

  server.on("/", handleRoot);

  server.on("/score", [](){
    Serial.println(server.client().remoteIP().toString() + " scored " + server.arg("v") + "/5");
    server.send(200, "text/plain", "OK");
  });

  // Captive Portal Redirect
  server.onNotFound([]() {
    server.sendHeader("Location", "http://192.168.4.1/", true);
    server.send(302, "text/plain", ""); 
  });
  
  server.begin();
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}