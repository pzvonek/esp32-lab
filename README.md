# 🚀 ESP32-LAB

Tento repozitář dokumentuje můj postupný vývoj a experimenty s platformou **ESP32-WROOM** na systému macOS. Cílem je sestavení multifunkčního nástroje pro analýzu bezdrátových sítí (nRFBox).

## 📊 Přehled projektů (/src)

| Soubor | Název projektu | Funkcionalita |
| :--- | :--- | :--- |
| `projekt-01-blink.cpp` | **Blink** | Základní ověření funkčnosti desky a nahrávání kódu. |
| `projekt-02-monitor.cpp` | **Serial Hello** | Test obousměrné komunikace s macOS přes Serial Monitor. |
| `projekt-03-dotyk.cpp` | **Touch Sensor** | Čtení kapacitních dat z pinu D4 bez nutnosti fyzických tlačítek. |
| `projekt-04-wifi.cpp` | **WiFi Scanner** | Vyhledávání okolních sítí a výpis síly signálu (RSSI) na OLED. |
| `main.cpp` | **nRFBox Lite** | Hlavní rozhraní s menu, SPI komunikací a nRF24 sniffingem. |

---

## 🔌 Hardware & Zapojení

### Klíčové komponenty
* **MCU:** ESP32-WROOM-32D
* **Displej:** 1.3" OLED I2C (SH1106) - 128x64 px
* **RF Modul:** nRF24L01+ (SPI komunikace)

### Schéma pinů (Wiring)

#### 📺 Displej (I2C)
- **VCC** -> 3.3V
- **GND** -> GND
- **SCL** -> GPIO 22
- **SDA** -> GPIO 21

#### 📡 nRF24L01+ (SPI)
- **VCC** -> 3.3V (Doporučeno přidat kondenzátor 10uF)
- **GND** -> GND
- **CE** -> GPIO 4
- **CSN** -> GPIO 5
- **SCK** -> GPIO 18
- **MOSI** -> GPIO 23
- **MISO** -> GPIO 19

---

## 🕹 Ovládání (Interface)

Protože projekt nepoužívá mechanická tlačítka, je ovládání vyřešeno pomocí **Touch Sensorů**:
* **PIN 15 (T3):** Funkce **NEXT** (přepínání v menu).
* **PIN 4 (T0):** Funkce **SELECT** (potvrzení volby - v přípravě).