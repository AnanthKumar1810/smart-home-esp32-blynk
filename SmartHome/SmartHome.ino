// Bench demo. By default commands appear on Serial only.
#define BLYNK_PRINT Serial
#include "config.h"
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

void updateChannel(int channel, int state) {
  if (state != 0 && state != 1) return;
  Serial.printf("V%d = %d\n", channel, state);
#if ENABLE_TEST_LEDS
  digitalWrite(channel == 1 ? 18 : 19, state ? HIGH : LOW);
#endif
}

BLYNK_WRITE(V1) { updateChannel(1, param.asInt()); }
BLYNK_WRITE(V2) { updateChannel(2, param.asInt()); }

void setup() {
  Serial.begin(9600);
#if ENABLE_TEST_LEDS
  pinMode(18, OUTPUT);
  pinMode(19, OUTPUT);
  updateChannel(1, 0);
  updateChannel(2, 0);
#endif
  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  Blynk.run();
}
