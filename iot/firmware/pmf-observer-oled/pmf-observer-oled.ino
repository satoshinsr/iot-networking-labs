#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <U8g2lib.h>

#include "secrets.h"

U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, 14, 12, U8X8_PIN_NONE);

WiFiClient espClient;
PubSubClient client(espClient);
String state = "IDLE";

void drawPmf() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x13_tf);
  u8g2.drawStr(0, 12, "802.11W / PMF LAB");
  u8g2.drawHLine(0, 15, 128);

  u8g2.setFont(u8g2_font_logisoso24_tr);
  u8g2.drawStr(0, 44, state.c_str());

  u8g2.setFont(u8g2_font_6x13_tf);
  if (state == "PMF-ON")         u8g2.drawStr(0, 61, "Mgmt frames protected");
  else if (state == "DROP")      u8g2.drawStr(0, 61, "Disconnect observed");
  else if (state == "WPA2-OPEN") u8g2.drawStr(0, 61, "Legacy auth / no PMF");
  else if (state == "RECOVERED") u8g2.drawStr(0, 61, "Client reassociated");
  else                           u8g2.drawStr(0, 61, "Observer ready");
  u8g2.sendBuffer();
}

void callback(char* topic, byte* payload, unsigned int len) {
  (void)topic;
  String m;
  for (unsigned int i = 0; i < len; i++) m += (char)payload[i];
  m.trim();
  state = m;
  drawPmf();
}

void reconnect() {
  while (!client.connected()) {
    String id = "ideaspark-pmf-" + String(ESP.getChipId(), HEX);
    if (client.connect(id.c_str())) {
      client.subscribe("lab/pmf/state");
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  drawPmf();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  client.setServer(MQTT_HOST, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}
