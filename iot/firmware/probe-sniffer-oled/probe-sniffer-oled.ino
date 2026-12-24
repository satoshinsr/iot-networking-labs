#include <ESP8266WiFi.h>
#include <U8g2lib.h>

extern "C" {
  #include "user_interface.h"
}

U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0, 14, 12, U8X8_PIN_NONE);

volatile unsigned long probeCount = 0;
volatile unsigned long anyMgmtCount = 0;
unsigned long lastDraw = 0;

struct LabRxControl {
  signed rssi:8;
  unsigned rate:4;
  unsigned is_group:1;
  unsigned:1;
  unsigned sig_mode:2;
  unsigned legacy_length:12;
  unsigned damatch0:1;
  unsigned damatch1:1;
  unsigned bssidmatch0:1;
  unsigned bssidmatch1:1;
  unsigned MCS:7;
  unsigned cwb:1;
  unsigned HT_length:16;
  unsigned Smoothing:1;
  unsigned Not_Sounding:1;
  unsigned:1;
  unsigned Aggregation:1;
  unsigned STBC:2;
  unsigned FEC_CODING:1;
  unsigned SGI:1;
  unsigned rxend_state:8;
  unsigned ampdu_cnt:8;
  unsigned channel:4;
  unsigned:12;
};

struct LabSnifferBuf {
  struct LabRxControl rx_ctrl;
  uint8_t buf[112];
  uint16_t cnt;
  uint16_t len;
};

void IRAM_ATTR snifferCb(uint8_t *buf, uint16_t len) {
  if (len <= 12) return;
  struct LabSnifferBuf *sniffer = (struct LabSnifferBuf*)buf;
  uint8_t frameControl = sniffer->buf[0];
  uint8_t frameType = (frameControl >> 2) & 0x03;
  uint8_t frameSubtype = (frameControl >> 4) & 0x0F;

  if (frameType == 0x00) {
    anyMgmtCount++;
    if (frameSubtype == 0x04) {
      probeCount++;
    }
  }
}

void drawProbes(unsigned long probes, unsigned long mgmt) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x13_tf);
  u8g2.drawStr(0, 12, "PROBE SNIFFER ONLY");
  u8g2.drawHLine(0, 15, 128);

  u8g2.setFont(u8g2_font_logisoso24_tr);
  u8g2.drawStr(0, 44, String(probes).c_str());

  u8g2.setFont(u8g2_font_6x13_tf);
  String bottom = "mgmt=" + String(mgmt);
  u8g2.drawStr(0, 61, bottom.c_str());
  u8g2.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  drawProbes(0, 0);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  wifi_promiscuous_enable(0);
  wifi_set_promiscuous_rx_cb(snifferCb);
  wifi_promiscuous_enable(1);
}

void loop() {
  if (millis() - lastDraw >= 2000) {
    lastDraw = millis();
    noInterrupts();
    unsigned long p = probeCount;
    unsigned long m = anyMgmtCount;
    interrupts();

    Serial.printf("probes=%lu mgmt=%lu\n", p, m);
    drawProbes(p, m);
  }
}
