#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

#define DHTPIN D4     // Pin del sensor
#define DHTTYPE DHT11  // o DHT22 si usas ese

const char* ssid = "";
const char* password = "";

DHT dht(DHTPIN, DHTTYPE);
ESP8266WebServer server(80);

void handleSensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float st = dht.computeHeatIndex(t,h);

  if (isnan(h) || isnan(t) || isnan(st)) {
    server.send(500, "application/json", "{\"error\":\"Failed to read DHT\"}");
    return;
  }

  String json = "{\"temperature\":";
  json += String(t, 2);
  json += ",\"humidity\":";
  json += String(h, 2);
  json += ",\"sensacionTermica\":";
  json += String(st,2);
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Conectado: ");
  Serial.println(WiFi.localIP());

  server.on("/sensor", handleSensor);
  server.begin();
  Serial.println("Servidor HTTP iniciado");
}

void loop() {
  server.handleClient();
}
