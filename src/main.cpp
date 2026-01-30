#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <SPI.h>
#include <RF24.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
RF24 radio(4, 5);

// Definice menu
const char* menuPolozky[] = {"1. WiFi Scanner", "2. nRF Sniffer", "3. BT Tracker", "4. System Info"};
int aktualniVolba = 0;
int pocetPolozek = 4;

void vykresliMenu() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(0, 10, "--- nRFBox MENU ---");

  for (int i = 0; i < pocetPolozek; i++) {
    if (i == aktualniVolba) {
      u8g2.drawStr(0, 25 + (i * 12), "> "); // Šipka u vybrané položky
    }
    u8g2.drawStr(10, 25 + (i * 12), menuPolozky[i]);
  }
  u8g2.sendBuffer();
}

void setup() {
  u8g2.begin();
  radio.begin();
  vykresliMenu();
}

void loop() {
  // Použijeme dotyk na pinu 15 jako tlačítko "NEXT"
  if (touchRead(15) < 30) { 
    aktualniVolba++;
    if (aktualniVolba >= pocetPolozek) aktualniVolba = 0;
    
    vykresliMenu();
    delay(300); // Ochrana proti vícenásobnému kliknutí
  }
}