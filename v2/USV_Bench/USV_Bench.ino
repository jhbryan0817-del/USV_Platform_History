// USV v2, dry bench only. F1 OUT, motor, propeller and servo removed.
// No motion commands, PWM, Wi-Fi or LoRa. Check pin levels before connecting a driver.
#include <Arduino.h>
#include <Wire.h>
#include "Frames.h"
#if !defined(WIFI_LoRa_32_V3) || !defined(CONFIG_IDF_TARGET_ESP32S3)
#error Select Heltec WiFi LoRa 32(V3) in the Espressif ESP32 board package.
#endif

constexpr uint8_t ADDRESS = 0x32;
constexpr int GPS_RX = 47, GPS_TX = 48, PI_SDA = 41, PI_SCL = 42;
constexpr int RPWM = 4, LPWM = 5, ENABLE_BOTH = 6, SERVO = 7;
Frames frames;
volatile uint8_t gpsRecent = 0;
bool busOK = false;

void answerPi() {
  static uint8_t reads = 0;
  const uint8_t reply[] = {0x55, 0x32, reads++, gpsRecent};
  Wire.write(reply, sizeof(reply));
}

void setup() {
  for (int pin : {ENABLE_BOTH, RPWM, LPWM, SERVO}) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  pinMode(LED_BUILTIN, OUTPUT);
  Serial1.begin(115200, SERIAL_8N1, GPS_RX, GPS_TX);
  Wire.onRequest(answerPi);
  busOK = Wire.begin(ADDRESS, PI_SDA, PI_SCL, 100000);
}

void loop() {
  static uint32_t last = 0;
  static bool received = false;
  for (int n = 0; n < 512 && Serial1.available(); ++n) {
    if (frames.feed(Serial1.read())) {
      last = millis();
      received = true;
    }
  }
  const uint32_t now = millis();
  if (now - last >= 3000) received = false;
  gpsRecent = received ? 1 : 0;
  // Fast blink = bus failed to start. Slow blink = waiting for valid data.
  // Solid light = recent checksum-valid serial data. This does not certify a fix.
  digitalWrite(LED_BUILTIN, busOK ? (received || now % 1000 < 160) : (now % 200 < 100));
  delay(2);
}

