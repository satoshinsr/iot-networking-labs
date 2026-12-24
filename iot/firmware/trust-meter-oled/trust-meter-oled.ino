#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <U8g2lib.h>
#include <Wire.h>

#include "secrets.h"

// ideaspark ESP8266 0.96" OLED: clock (SCL)=14 (D5), data (SDA)=12 (D6)
U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(
  U8G2_R0,
  /* clock=*/ 14,
  /* data=*/  12,
  /* reset=*/ U8X8_PIN_NONE
);

const int   MQTT_PORT = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

String currentState = "BOOT";

void renderScreen(const String& state) {
  u8g2.clearBuffer();

  // Top yellow zone (y = 0..15)
  u8g2.setFont(u8g2_font_6x13_tf);
  u8g2.drawStr(0, 12, "TLS TRUST METER");
  u8g2.drawHLine(0, 15, 128);

  // Main blue zone (y = 16..63)
  u8g2.setFont(u8g2_font_logisoso24_tr);
  u8g2.drawStr(0, 44, state.c_str());

  // Bottom learner cue
  u8g2.setFont(u8g2_font_6x13_tf);
  if (state == "GREEN") {
    u8g2.drawStr(0, 61, "TLS + HSTS verified");
  } else if (state == "AMBER") {
    u8g2.drawStr(0, 61, "HTTP / Portal unencr.");
  } else if (state == "RED") {
    u8g2.drawStr(0, 61, "Cert mismatch! STOP");
  } else if (state == "IDLE") {
    u8g2.drawStr(0, 61, "MQTT ready / waiting");
  } else {
    u8g2.drawStr(0, 61, "Connecting Wi-Fi...");
  }

  u8g2.sendBuffer();
}

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  msg.trim();

  if (msg == "GREEN" || msg == "AMBER" || msg == "RED" || msg == "OFF") {
    currentState = (msg == "OFF") ? "IDLE" : msg;
    renderScreen(currentState);
  }
}

void reconnect() {
  while (!client.connected()) {
    String clientId = "ideaspark-trust-" + String(ESP.getChipId(), HEX);
    if (client.connect(clientId.c_str())) {
      client.subscribe("lab/trust-meter/state");
      renderScreen(currentState);
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  renderScreen("BOOT");

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  client.setServer(MQTT_HOST, MQTT_PORT);
  client.setCallback(callback);
  currentState = "IDLE";
  renderScreen(currentState);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();
}
