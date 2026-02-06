# ESP32 Feather V2 + GC9A01 Round TFT Display

This project demonstrates how to use an **Adafruit Feather ESP32 V2** with a **GC9A01 240×240 round color TFT display** over **SPI**.  
It is the foundation for a future **OBD-II gear display** project.

At this stage, the project:
- Initializes the GC9A01 display
- Uses hardware SPI on the Feather ESP32 V2
- Draws colored text on the round screen
- Confirms correct wiring and display driver setup

---

## Hardware Used

- **Adafruit ESP32 Feather V2**
- **GC9A01 240×240 Round Color TFT (SPI)**
- Jumper wires
- USB cable for power and programming

---

## Important Note About SPI vs I2C

Although the display labels its pins as **SCL** and **SDA**, this display **does NOT use I2C**.

| Display Label | Actual Function |
|--------------|-----------------|
| SCL | SPI Clock (SCK) |
| SDA | SPI Data In (MOSI) |

The Feather’s **I2C SDA/SCL pins are NOT used** for this display.

---

## Wiring Diagram

### Power
| Feather ESP32 V2 | Display |
|-----------------|---------|
| 3V | VCC |
| GND | GND |

### SPI Signals
| Feather ESP32 V2 Pin | GPIO | Display Pin |
|---------------------|------|-------------|
| SCK | GPIO5 | SCL |
| MOSI (MO) | GPIO19 | SDA |

*(MISO is not required for the GC9A01 display)*

### Control Pins
| Feather ESP32 V2 Pin | GPIO | Display Pin |
|---------------------|------|-------------|
| D27 | GPIO27 | DC |
| D33 | GPIO33 | CS |
| D32 | GPIO32 | RST |

### Optional
If your display has a **BL / LED** pin:
- Connect it to **3V** for always-on backlight

---

## Required Arduino Libraries

Install the following via **Arduino Library Manager**:

- **Adafruit GFX Library**
- **Adafruit GC9A01A**
- **Adafruit BusIO** (installed automatically)

---

## Code Overview

The sketch:
- Initializes hardware SPI using Feather ESP32 V2 pin mapping
- Initializes the GC9A01 display
- Clears the screen
- Draws text using RGB color values

---

## Example Code

```cpp
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

// Control pins
#define TFT_DC   27
#define TFT_CS   33
#define TFT_RST  32

Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  delay(200);

  // Feather ESP32 V2 SPI pins
  // SCK = GPIO5, MOSI = GPIO19, MISO = GPIO21 (not used by display)
  SPI.begin(5, 21, 19);

  tft.begin();
  tft.setRotation(0);
  tft.fillScreen(GC9A01A_BLACK);

  tft.setTextColor(GC9A01A_CYAN);
  tft.setTextSize(3);
  tft.setCursor(35, 90);
  tft.print("Hello!");

  tft.setTextSize(2);
  tft.setCursor(30, 140);
  tft.print("Feather ESP32");
}

void loop() {}
