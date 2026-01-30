#include <Arduino.h>

// Většina WROOM desek má vestavěnou LED na pinu 2
#define LED_PIN 2

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("Startuju ESP32...");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  Serial.println("LED svítí");
  delay(100);
  
  digitalWrite(LED_PIN, LOW);
  Serial.println("LED nesvítí");
  delay(100);
}