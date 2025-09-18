#include "AsyncTCP.h"
#include "ESPAsyncWebServer.h"
#include <LittleFS.h>
#include <WiFi.h>

AsyncWebServer server(80);

const char* ssid = "<redacted">;
const char* password = "<redacted>";

void setup(){
  Serial.begin(19200);
  const IPAddress ip(192,168,1,144);
  const IPAddress gateway(192,168,1,1);
  const IPAddress subnet(255,255,255,0);
  WiFi.config(ip, gateway, subnet);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  if (WiFi.waitForConnectResult() != WL_CONNECTED) {
    Serial.printf("error connecting to wifi\n");
    return;
  }
  if (!LittleFS.begin()){
    Serial.println("error mounting littlefs\n");
    return;
  }


  server.on("/", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(LittleFS, "/index.html", "text/html");
  });
  server.serveStatic("/", LittleFS, "/");

  server.begin();
}

void loop(){
}