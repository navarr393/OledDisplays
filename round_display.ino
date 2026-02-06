#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

// Your chosen control pins
#define TFT_DC   27
#define TFT_CS   33
#define TFT_RST  32

Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  delay(200);

  // Feather ESP32 V2 hardware SPI pins (from your diagram)
  // SCK = GPIO5, MOSI = GPIO19, MISO = GPIO21 (not used by this display, but fine to specify)
  SPI.begin(5 /*SCK*/, 21 /*MISO*/, 19 /*MOSI*/);

  tft.begin();
  tft.setRotation(0);
  tft.fillScreen(GC9A01A_RED);

  tft.setTextColor(GC9A01A_WHITE);
  tft.setTextSize(4);
  tft.setCursor(35, 90);
  tft.print("Raceway");

  tft.setTextSize(4);
  tft.setCursor(35, 140);
  tft.print("Hub");
}

void loop() {}