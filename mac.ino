#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.print("Adresse MAC de cette ESP32 : ");
  Serial.println(WiFi.macAddress());
}

void loop() {
}
