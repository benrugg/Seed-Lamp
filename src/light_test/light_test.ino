#include <Adafruit_NeoPixel.h>

#include "patterns.h"

// On the XIAO ESP32-C3, D3 is GPIO5. The BFF accepts this signal at A3.
constexpr uint8_t kDataPin = 5;
constexpr uint32_t kFrameMs = 20;
struct Effect {
  const char* name;
  uint32_t loopMs;
  Rgbw (*draw)(uint8_t pixel, uint32_t timeMs);
};

constexpr Effect kHolidayShow = {nullptr, kShowMs, renderPixel};
constexpr Effect kRainbowStrobe = {"E08: Rainbow strobe", kStrobeLoopMs, renderRainbowStrobe};
constexpr Effect kSpiral = {"E09: Spiral", kSpiralLoopMs, renderSpiral};
constexpr Effect kEffect = kSpiral;

Adafruit_NeoPixel pixels(kPixelCount, kDataPin, NEO_GRBW + NEO_KHZ800);
uint32_t lastFrameMs = 0;
uint32_t showMs = 0;
const char* currentScene = nullptr;

void drawFrame() {
  const char* scene = kEffect.name ? kEffect.name : sceneName(showMs);
  if (scene != currentScene) {
    currentScene = scene;
    if (!kEffect.name) {
      Serial.print("E04: ");
    }
    Serial.println(currentScene);
  }

  for (uint8_t pixel = 0; pixel < kPixelCount; ++pixel) {
    const Rgbw color = kEffect.draw(pixel, showMs);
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
  showMs = (showMs + elapsedMs % kEffect.loopMs) % kEffect.loopMs;
  drawFrame();
}
