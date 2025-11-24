#include <esp_now.h>
#include <WiFi.h>

#define BUTTON_PIN 4   // Bouton sur GPIO4 (avec résistance pull-up interne)

// 🔹 Adresse MAC du récepteur à modifier selon ta carte
uint8_t adresseMACRecepteur[] = {0x24, 0x0A, 0xC4, 0xAF, 0x4F, 0xEC};

typedef struct struct_message {
  int ledState;
} struct_message;

struct_message message;

int lastButtonState = HIGH;
int ledState = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Erreur d'initialisation ESP-NOW");
    return;
  }

  esp_now_peer_info_t peerInfo;
  memcpy(peerInfo.peer_addr, adresseMACRecepteur, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Erreur ajout peer");
    return;
  }

  Serial.println("Émetteur prêt ✅");
}

void loop() {
  int buttonState = digitalRead(BUTTON_PIN);

  // Détection d’un appui (transition HIGH → LOW)
  if (buttonState == LOW && lastButtonState == HIGH) {
    ledState = !ledState;  // Inverser l'état de la LED
    message.ledState = ledState;

    esp_now_send(adresseMACRecepteur, (uint8_t *)&message, sizeof(message));

    Serial.print("Bouton pressé → Message envoyé : ");
    Serial.println(ledState ? "LED ON" : "LED OFF");

    delay(300); // Anti-rebond
  }

  lastButtonState = buttonState;
}
