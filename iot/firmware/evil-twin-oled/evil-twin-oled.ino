#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <U8g2lib.h>

#include "secrets.h"

U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, 14, 12, U8X8_PIN_NONE);

const int   MQTT_PORT = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

String activeUser = "lab";
String metric = "0";

void drawTelemetry() {
  u8g2.clearBuffer();

  // Top yellow zone
  u8g2.setFont(u8g2_font_6x13_tf);
  String header = "ET " + activeUser + " PORTAL";
  u8g2.drawStr(0, 12, header.c_str());
  u8g2.drawHLine(0, 15, 128);

  // Main blue zone
  u8g2.setFont(u8g2_font_logisoso24_tr);
  String big = (metric == "ACK") ? "ACK" : ("H:" + metric);
  u8g2.drawStr(0, 44, big.c_str());

  // Bottom cue
  u8g2.setFont(u8g2_font_6x13_tf);
  if (metric == "ACK") u8g2.drawStr(0, 61, "Demo alias logged");
  else               u8g2.drawStr(0, 61, "Check URL & TLS cert");

  u8g2.sendBuffer();
}

void callback(char* topic, byte* payload, unsigned int len) {
  String m;
  for (unsigned int i = 0; i < len; i++) m += (char)payload[i];
  m.trim();

  int colon = m.indexOf(':');
  if (colon > 0) {
    activeUser = m.substring(0, colon);
    metric = m.substring(colon + 1);
  } else {
    activeUser = "lab";
    metric = m;
  }
  metric.trim();
  drawTelemetry();
}

void reconnect() {
  while (!client.connected()) {
    String id = "ideaspark-et-" + String(ESP.getChipId(), HEX);
    if (client.connect(id.c_str())) {
      client.subscribe("lab/evil-twin/clients");
      drawTelemetry();
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  drawTelemetry();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  client.setServer(MQTT_HOST, MQTT_PORT);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}
