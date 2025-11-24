#include <esp_now.h>
#include <WiFi.h>

#define LED_PIN 2

typedef struct struct_message {
  int ledState;
} struct_message;

struct_message message;

void onReceive(const uint8_t *mac, const uint8_t *incomingData, int len) {
  memcpy(&message, incomingData, sizeof(message));
  Serial.print("Reçu : ");
  Serial.println(message.ledState);
  
  if (message.ledState == 1) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Erreur d'initialisation ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(onReceive);
}

void loop() {
}
