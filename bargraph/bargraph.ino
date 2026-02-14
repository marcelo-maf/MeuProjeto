#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "ESP32-Web";
const char* password = "12345678";
const int led1 = 2;
const int pinoPot = 34;

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

const char index_html[] PROGMEM = R"rawliteral(

<!DOCTYPE HTML><html><head>

<meta charset="UTF-8">
<style>
body { font-family: Arial; text-align: center; }
.card { background: white; padding: 20px; border: 1px solid #ccc; display: inline-block; }
.bar-container { width: 100%; background: #ddd; height: 30px; }
.bar { height: 100%; width: 0%; background: #2196F3; }
</style>
</head><body>
<h2>Controle ESP32</h2>
<div class="card">
<button onclick="enviar('L1')">LIGAR LED</button>
<button onclick="enviar('D1')">DESLIGAR LED</button>
</div>
<div class="card">
<h3>Potenciometro: <span id="val">0</span></h3>
<div class="bar-container"><div id="barra" class="bar"></div></div>
</div>
<script>
var gateway = ws://${window.location.hostname}/ws;
var websocket;
function initWS() {
websocket = new WebSocket(gateway);
websocket.onmessage = (event) => {
document.getElementById('val').innerHTML = event.data;
document.getElementById('barra').style.width = (event.data / 4095 * 100) + "%";
};
websocket.onclose = () => { setTimeout(initWS, 2000); };
}
function enviar(msg) { websocket.send(msg); }
window.onload = initWS;
</script>
</body></html>)rawliteral";

void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t data, size_t len) {
if (type == WS_EVT_DATA) {
data[len] = 0;
String msg = (char)data;
if (msg == "L1") digitalWrite(led1, HIGH);
if (msg == "D1") digitalWrite(led1, LOW);
}
}

void setup() {
Serial.begin(115200);
pinMode(led1, OUTPUT);
WiFi.softAP(ssid, password);
ws.onEvent(onEvent);
server.addHandler(&ws);
server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
request->send_P(200, "text/html", index_html);
});
server.begin();
}

void loop() {
static unsigned long t = 0;
if (millis() - t > 150) {
ws.textAll(String(analogRead(pinoPot)));
t = millis();
}
ws.cleanupClients();
}
