#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_Rede";
const char* password = "12345678";

WebServer server(80);

const int led1Pin = 18;
const int led2Pin = 19;

bool led1State = false;
bool led2State = false;

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<style>";
  html += "html { font-family: Helvetica; text-align: center; margin-top: 50px; }";
  html += ".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px; font-size: 24px; margin: 10px; cursor: pointer; }";
  html += ".off { background-color: #555555; }";
  html += "</style></head><body>";
  html += "<h1>ESP32 Web Server</h1>";

  html += "<h2>LED 1</h2>";
  html += "<p>State: " + String(led1State ? "ON" : "OFF") + "</p>";
  if (led1State) {
    html += "<p><a href='/led1/off'><button class='button off'>OFF</button></a></p>";
  } else {
    html += "<p><a href='/led1/on'><button class='button'>ON</button></a></p>";
  }

  html += "<h2>LED 2</h2>";
  html += "<p>State: " + String(led2State ? "ON" : "OFF") + "</p>";
  if (led2State) {
    html += "<p><a href='/led2/off'><button class='button off'>OFF</button></a></p>";
  } else {
    html += "<p><a href='/led2/on'><button class='button'>ON</button></a></p>";
  }

  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleLed1On() {
  led1State = true;
  digitalWrite(led1Pin, HIGH);
  handleRoot();
}

void handleLed1Off() {
  led1State = false;
  digitalWrite(led1Pin, LOW);
  handleRoot();
}

void handleLed2On() {
  led2State = true;
  digitalWrite(led2Pin, HIGH);
  handleRoot();
}

void handleLed2Off() {
  led2State = false;
  digitalWrite(led2Pin, LOW);
  handleRoot();
}

void setup() {
  Serial.begin(115200);

  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  digitalWrite(led1Pin, LOW);
  digitalWrite(led2Pin, LOW);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println("Access Point created!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/led1/on", handleLed1On);
  server.on("/led1/off", handleLed1Off);
  server.on("/led2/on", handleLed2On);
  server.on("/led2/off", handleLed2Off);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}
