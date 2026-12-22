#include <WiFi.h>
#include <esp_now.h>

const int BUTTON_PIN = 0;   // BOOT button
const int LED_PIN = 2;      // onboard D2 LED

uint8_t broadcastAddr[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
uint8_t colour = 0;         // 1=red, 2=blue, 3=green
bool lastState = HIGH;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.setChannel(1);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW failed");
    while (true) delay(1000);
  }

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, broadcastAddr, 6);
  peer.channel = 1;
  peer.encrypt = false;
  esp_now_add_peer(&peer);

  Serial.println("Sender ready. Press BOOT.");
}

void loop() {
  bool state = digitalRead(BUTTON_PIN);

  if (lastState == HIGH && state == LOW) {
    colour = colour % 3 + 1;              // 1, 2, 3, 1...
    uint8_t msg[2] = {0xA5, colour};      // 0xA5 = our project ID

    digitalWrite(LED_PIN, HIGH);
    for (int i = 0; i < 3; i++) {         // repeat in case one is lost
      esp_now_send(broadcastAddr, msg, sizeof(msg));
      delay(10);
    }
    digitalWrite(LED_PIN, LOW);

    Serial.printf("Sent colour %d\n", colour);
  }

  lastState = state;
  delay(30);                              // debounce
}
