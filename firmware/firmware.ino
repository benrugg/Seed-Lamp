#include <Adafruit_NeoPixel.h>

// On the XIAO ESP32-C3, D3 is GPIO5. The BFF accepts this signal at A3.
constexpr uint8_t kDataPin = 5;
constexpr uint16_t kPixelCount = 7;
constexpr uint8_t kBrightness = 32;  // Low initial USB-powered test.

Adafruit_NeoPixel pixels(kPixelCount, kDataPin, NEO_GRBW + NEO_KHZ800);

void setup() {
  Serial.begin(115200);
  pixels.begin();
  pixels.setBrightness(kBrightness);
  pixels.clear();
  pixels.show();

  // Use the separate warm-white emitter, not a mix of RGB.
  pixels.fill(pixels.Color(0, 0, 0, 255));
  pixels.show();
  Serial.println("E01: warm white, 7 pixels, brightness 32/255");
}

void loop() {
  // Static first-light experiment. No serial connection required.
  delay(100);
}
