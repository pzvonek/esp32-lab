#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <WiFi.h> // Tato knihovna ovládá Wi-Fi v ESP32

// Nastavení displeje (pořád ten náš známý SH1106)
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

void setup() {
  u8g2.begin();
  
  // Přepneme Wi-Fi do módu "stanice", aby mohla skenovat, ne vysílat
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(); // Odpojíme se od všeho, abychom měli čistý stůl
  
  delay(100);
}

void loop() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr); // Menší písmo, aby se nám tam vešlo víc sítí
  u8g2.drawStr(0, 10, "Skenuji site...");
  u8g2.sendBuffer();

  // Spustíme skenování a uložíme si počet nalezených sítí
  int n = WiFi.scanNetworks();

  u8g2.clearBuffer();
  if (n == 0) {
    u8g2.drawStr(0, 30, "Zadne site nenalezeny");
  } else {
    // Vypíšeme počet nalezených sítí
    u8g2.setCursor(0, 10);
    u8g2.print("Nalezeno: ");
    u8g2.print(n);

    // Vypíšeme prvních 5 sítí (víc se jich na displej nevejde)
    for (int i = 0; i < (n > 5 ? 5 : n); ++i) {
      u8g2.setCursor(0, 22 + (i * 10)); // Každý řádek o 10 pixelů níž
      
      // Vypíšeme název sítě (SSID) a sílu signálu (RSSI)
      u8g2.print(i + 1);
      u8g2.print(": ");
      u8g2.print(WiFi.SSID(i).substring(0, 12)); // Zkrátíme název, ať nepřeteče
      u8g2.print(" (");
      u8g2.print(WiFi.RSSI(i)); // Čím blíže nule, tím silnější signál
      u8g2.print(")");
    }
  }

  u8g2.sendBuffer();

  // Počkáme 5 sekund, než začneme skenovat znovu
  delay(5000);
}