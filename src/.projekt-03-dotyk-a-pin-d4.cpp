#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// Nastavení displeje (stejné jako minule)
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// Definujeme pin, na kterém budeme měřit dotyk
const int touchPin = 4; 
int touchValue = 0;

void setup() {
  u8g2.begin();
}

void loop() {
  // Přečteme hodnotu z dotykového senzoru (vrací 0 až cca 100)
  // Čím víc se dotýkáš, tím nižší číslo to obvykle vrací (kapacita klesá)
  touchValue = touchRead(touchPin);

  u8g2.clearBuffer();

  // Nadpis
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(0, 15, "DOTYKOVY SENZOR");

  // Vypíšeme surové číslo pro ladění
  u8g2.setCursor(0, 35);
  u8g2.print("Hodnota: ");
  u8g2.print(touchValue);

  // Nakreslíme grafický ukazatel (obdélník)
  // map() převede hodnotu dotyku na šířku pruhu (0-128 pixelů)
  // Poznámka: Pokud se čísla chovají opačně, prohoď v map 0, 80 na 80, 0
  int barWidth = map(touchValue, 0, 80, 128, 0); 
  
  // Vykreslení rámečku pruhu
  u8g2.drawFrame(0, 45, 128, 15); 
  // Výplň pruhu podle dotyku
  u8g2.drawBox(0, 45, barWidth, 15);

  u8g2.sendBuffer();
  
  delay(50); // Rychlá odezva, aby to působilo plynule
}