// ESP32 in the ambulance: sends the patient's values to ThingSpeak every 15 seconds.
// The values are simulated. With real sensors, replace simulated_vitals().

#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>

#include <patient.h>

#include "secrets.h"

uint32_t last_send_ms = 0;

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
}

void loop() {
  if (millis() - last_send_ms < SEND_INTERVAL_MS) return;
  last_send_ms = millis();

  Vitals vitals = simulated_vitals(millis());
  Serial.printf("patient %s\n", status_text(check_patient(&vitals)));

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("no WiFi, this reading is not sent");
    return;
  }

  char url[160];
  if (!thingspeak_url(url, sizeof url, THINGSPEAK_KEY, &vitals)) return;

  WiFiClientSecure client;
  client.setInsecure();  // demo only: does not check that the server is ThingSpeak
  HTTPClient http;
  http.begin(client, url);
  int code = http.GET();
  Serial.printf("ThingSpeak answered %d\n", code);
  http.end();
}
