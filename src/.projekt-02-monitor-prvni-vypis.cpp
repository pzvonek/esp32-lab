#include <Arduino.h>
#include <U8g2lib.h> // Knihovna pro ovládání displeje
#include <Wire.h>    // Knihovna pro I2C komunikaci

// Tímto příkazem řekneme programu, jaký máme displej (SH1106, 128x64)
// a které piny používáme pro I2C komunikaci (SCL=22, SDA=21)
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

int pocitadlo = 0; // Tady si budeme ukládat číslo, které budeme zvyšovat

void setup() {
  // Inicializace (nastartování) displeje
  u8g2.begin();
}

void loop() {
  pocitadlo++; // Každou sekundu přičteme k číslu jedničku

  u8g2.clearBuffer();					// 1. Vymažeme "virtuální papír" v paměti

  // NASTAVENÍ PÍSMA A TEXTU 1
  u8g2.setFont(u8g2_font_ncenB08_tr);	// Vybereme si font (styl písma)
  u8g2.drawStr(0, 20, "AHOJ PATRIKU!"); // Napíšeme text na pozici X=0, Y=20

  // NASTAVENÍ PÍSMA A TEXTU 2
  u8g2.setFont(u8g2_font_6x12_tr);      // Vybereme menší, jednodušší font
  u8g2.drawStr(0, 40, "ESP32 je online"); 

  // VÝPIS PROMĚNNÉ (ČÍSLA)
  u8g2.setCursor(0, 60);                // Nastavíme "kurzor" na spodní řádek
  u8g2.print("Sekundy: ");              // Vypíšeme statický text
  u8g2.print(pocitadlo);                // Vypíšeme aktuální hodnotu počítadla

  u8g2.sendBuffer();					// 2. Teď všechno, co jsme "nakreslili", pošleme na displej

  delay(1000); // Počkáme jednu sekundu (1000 milisekund) než začneme znovu
}