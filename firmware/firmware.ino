#include <Adafruit_NeoPixel.h>

#include "patterns.h"

// On the XIAO ESP32-C3, D3 is GPIO5. The BFF accepts this signal at A3.
constexpr uint8_t kDataPin = 5;
constexpr uint32_t kFrameMs = 20;

Adafruit_NeoPixel pixels(kPixelCount, kDataPin, NEO_GRBW + NEO_KHZ800);
uint32_t lastFrameMs = 0;
uint32_t showMs = 0;
const char* currentScene = nullptr;

void drawFrame() {
  const char* scene = sceneName(showMs);
  if (scene != currentScene) {
    currentScene = scene;
    Serial.print("E04: ");
    Serial.println(currentScene);
  }

  for (uint8_t pixel = 0; pixel < kPixelCount; ++pixel) {
    const Rgbw color = renderPixel(pixel, showMs);
    pixels.setPixelColor(pixel, color.red, color.green, color.blue, color.white);
  }
  pixels.show();
}

void setup() {
  Serial.begin(115200);
  pixels.begin();
  drawFrame();
  lastFrameMs = millis();
}

void loop() {
  const uint32_t now = millis();
  const uint32_t elapsedMs = now - lastFrameMs;
  if (elapsedMs < kFrameMs) {
    return;
  }
  lastFrameMs = now;
  showMs = (showMs + elapsedMs % kShowMs) % kShowMs;
  drawFrame();
}
