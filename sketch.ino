#include <Arduino.h>

#define PIR_PIN 13
#define LED_PIN 2
#define TIMEOUT_MS 5000UL  // 5 seconds

unsigned long last_motion_time = 0;
bool room_occupied = false;

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  Serial.begin(115200);
  Serial.println("ESP32 System Ready: Monitoring Room Occupancy...");
}

void loop() {
  int motion = digitalRead(PIR_PIN);
  unsigned long now = millis();

  if (motion == HIGH) {
    last_motion_time = now;

    if (!room_occupied) {
      room_occupied = true;
      digitalWrite(LED_PIN, HIGH);

      Serial.println("Motion Detected! Status: OCCUPIED -> Light ON");
    }
  }
  else {
    if (room_occupied && (now - last_motion_time >= TIMEOUT_MS)) {
      room_occupied = false;
      digitalWrite(LED_PIN, LOW);

      Serial.println("No Motion for 5s. Status: VACANT -> Light OFF (Saving Energy)");
    }
  }

  delay(100);
}
