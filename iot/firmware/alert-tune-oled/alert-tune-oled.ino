#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <U8g2lib.h>

#include "secrets.h"

U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, 14, 12, U8X8_PIN_NONE);

const int   MQTT_PORT = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

String activeUser = "lab";
String state = "OK";

void drawState() {
  u8g2.clearBuffer();

  // Top yellow header shows active learner + lab title
  u8g2.setFont(u8g2_font_6x13_tf);
  String header = "SOC " + activeUser + " TUNE";
  u8g2.drawStr(0, 12, header.c_str());
  u8g2.drawHLine(0, 15, 128);

  // Main blue zone shows OK / WARN / ALERT / IDLE
  u8g2.setFont(u8g2_font_logisoso24_tr);
  u8g2.drawStr(0, 44, state.c_str());

  // Bottom cue
  u8g2.setFont(u8g2_font_6x13_tf);
  if (state == "OK")         u8g2.drawStr(0, 61, "Within baseline");
  else if (state == "WARN")  u8g2.drawStr(0, 61, "Threshold crossed");
  else if (state == "ALERT") u8g2.drawStr(0, 61, "Burst! Triage now");
  else                       u8g2.drawStr(0, 61, "Session idle");

  u8g2.sendBuffer();
}

void callback(char* topic, byte* payload, unsigned int len) {
  String m;
  for (unsigned int i = 0; i < len; i++) m += (char)payload[i];
  m.trim();

  int colon = m.indexOf(':');
  String userPart = "lab";
  String statePart = m;

  if (colon > 0) {
    userPart = m.substring(0, colon);
    statePart = m.substring(colon + 1);
  }
  statePart.trim();

  if (statePart == "OK" || statePart == "WARN" || statePart == "ALERT" || statePart == "IDLE") {
    activeUser = userPart;
    state = statePart;
    drawState();
  }
}

void reconnect() {
  while (!client.connected()) {
    String id = "ideaspark-soc-" + String(ESP.getChipId(), HEX);
    if (client.connect(id.c_str())) {
      client.subscribe("lab/alert-tune/state");
      drawState();
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  drawState();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  client.setServer(MQTT_HOST, MQTT_PORT);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}
