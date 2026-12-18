#pragma once

#include <stdint.h>

constexpr uint8_t kPixelCount = 7;
constexpr uint32_t kSceneMs = 14000;
constexpr uint32_t kShowMs = 5 * kSceneMs;
constexpr uint32_t kStrobePeriodMs = 500;
constexpr uint32_t kStrobeLoopMs = kPixelCount * kStrobePeriodMs;
constexpr uint32_t kSpiralTurnMs = 960;
constexpr uint32_t kSpiralLoopMs = 24000;
static_assert(kSpiralLoopMs % kSpiralTurnMs == 0, "Finish a whole turn at the color wrap");

struct Rgbw {
  uint8_t red;
  uint8_t green;
  uint8_t blue;
  uint8_t white;
};

// Pixel 0 is the center. Pixels 1–6 form the outer ring in data order.
Rgbw renderPixel(uint8_t pixel, uint32_t showMs);
const char* sceneName(uint32_t showMs);
Rgbw renderRainbowStrobe(uint8_t pixel, uint32_t showMs);
Rgbw renderSpiral(uint8_t pixel, uint32_t showMs);
