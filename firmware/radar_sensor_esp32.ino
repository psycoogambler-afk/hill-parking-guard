#include <WiFi.h>
#include <WebServer.h>
const char* SSID = "YOUR_WIFI";
const char* PASS = "YOUR_PASSWORD";
const int TRIG = 5, ECHO = 18;   // ECHO through a voltage divider (5V -> 3.3V)
WebServer server(80);
float cm = -1;
unsigned long last = 0, lastPrint = 0;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  WiFi.begin(SSID, PASS);
  server.on("/data", []() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", "{\"wall\":" + String(cm) + ",\"ground\":-1}");
  });
  server.begin();
}

void loop() {
  server.handleClient();
  if (millis() - last < 150) return;
  last = millis();
  digitalWrite(TRIG, LOW);  delayMicroseconds(3);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long us = pulseIn(ECHO, HIGH, 30000);
  cm = us ? us * 0.0343 / 2 : -1;
  if (millis() - lastPrint > 1000) {
    lastPrint = millis();
    Serial.print("IP: "); Serial.print(WiFi.localIP());
    Serial.print("   Distance: "); Serial.println(cm);
  }
}
