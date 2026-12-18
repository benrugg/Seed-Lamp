#include "patterns.h"

#include <math.h>

namespace {
constexpr uint32_t kFadeMs = 2500;
constexpr float kChannelBudget = 128.0f;
constexpr float kSpiralChannelBudget = 255.0f;

struct Light {
  float red;
  float green;
  float blue;
  float white;
};

constexpr Light kRainbow[kPixelCount] = {
  {128, 0, 0, 0},   // Red
  {96, 32, 0, 0},   // Orange
  {64, 64, 0, 0},   // Yellow
  {0, 128, 0, 0},   // Green
  {0, 64, 64, 0},   // Cyan
  {0, 0, 128, 0},   // Blue
  {64, 0, 64, 0},   // Violet
};

float wave(float cycles) {
  constexpr float kTau = 6.2831853f;
  return 0.5f - 0.5f * cosf(kTau * cycles);
}

float ease(float amount) {
  return amount * amount * (3.0f - 2.0f * amount);
}

float phase(uint32_t timeMs, uint32_t periodMs) {
  return static_cast<float>(timeMs % periodMs) / periodMs;
}

Light mix(Light a, Light b, float amount) {
  return {
    a.red + (b.red - a.red) * amount,
    a.green + (b.green - a.green) * amount,
    a.blue + (b.blue - a.blue) * amount,
    a.white + (b.white - a.white) * amount,
  };
}

Light candlelight(uint8_t pixel, uint32_t timeMs) {
  const float breath = wave(phase(timeMs, 6100) + 0.08f * pixel);
  const float drift = wave(phase(timeMs, 8700) - 0.11f * pixel);
  return {12 + 44 * breath, 3 + 16 * breath, 0, 18 + 46 * drift};
}

Light garland(uint8_t pixel, uint32_t timeMs) {
  const float breath = wave(phase(timeMs, 5400) + 0.12f * pixel);
  if (pixel == 0) {
    return {24 + 25 * breath, 8 + 14 * breath, 0, 38 + 20 * breath};
  }

  // Cranberry and evergreen trade places around the center flame.
  const float swap = wave(phase(timeMs, 9400) + 0.5f * (pixel % 2));
  const Light cranberry = {32 + 56 * breath, 1, 3, 14 + 18 * breath};
  const Light evergreen = {1, 22 + 52 * breath, 9 + 7 * breath, 14 + 18 * breath};
  return mix(cranberry, evergreen, ease(swap));
}

Light tinsel(uint8_t pixel, uint32_t timeMs) {
  const float breath = wave(phase(timeMs, 4900));
  if (pixel == 0) {
    return {25, 13, 0, 31 + 36 * breath};
  }

  // A broad crest moves around the ring while a smaller glint trails it.
  const float position = (pixel - 1) / 6.0f;
  const float orbit = phase(timeMs, 3800) - position + 0.5f;
  const float head = wave(orbit);
  const float tail = wave(orbit + 0.24f);
  return {15 + 37 * tail * tail, 5 + 18 * tail * tail, 2, 15 + 62 * head * head * head};
}

Light winterSky(uint8_t pixel, uint32_t timeMs) {
  const float shimmer = wave(phase(timeMs, 5300 + 730 * pixel) + 0.27f * pixel);
  const float glint = shimmer * shimmer * shimmer * shimmer;
  return {4 + 10 * glint, 9 + 15 * glint, 16 + 34 * (1 - shimmer), 16 + 66 * glint};
}

Light ornaments(uint8_t pixel, uint32_t timeMs) {
  const float breath = wave(phase(timeMs, 5600) + 0.17f * pixel);
  if (pixel == 0) {
    return {24, 11, 0, 26 + 57 * breath};
  }

  constexpr Light colors[] = {
    {85, 2, 7, 15},    // Garnet
    {49, 24, 1, 33},   // Champagne
    {2, 65, 24, 15},   // Spruce
    {47, 5, 43, 17},   // Plum
    {3, 29, 64, 16},   // Sapphire
    {81, 17, 0, 18},   // Copper
  };
  return mix({3, 2, 0, 12}, colors[pixel - 1], 0.22f + 0.78f * breath);
}

struct Scene {
  const char* name;
  Light (*draw)(uint8_t pixel, uint32_t timeMs);
};

constexpr Scene kScenes[] = {
  {"Candlelight", candlelight},
  {"Garland", garland},
  {"Tinsel", tinsel},
  {"Winter Sky", winterSky},
  {"Ornaments", ornaments},
};
constexpr uint8_t kSceneCount = sizeof(kScenes) / sizeof(kScenes[0]);
static_assert(kShowMs == kSceneCount * kSceneMs, "Update the show length when adding scenes");

Rgbw limitOutput(Light light, float channelBudget = kChannelBudget) {
  // Scale from the original E03 budget while keeping RGB and white under one cap.
  // Truncate after scaling so quantizing four channels cannot exceed the cap.
  const float total = light.red + light.green + light.blue + light.white;
  const float scale = channelBudget / (total > kChannelBudget ? total : kChannelBudget);
  return {
    static_cast<uint8_t>(light.red * scale),
    static_cast<uint8_t>(light.green * scale),
    static_cast<uint8_t>(light.blue * scale),
    static_cast<uint8_t>(light.white * scale),
  };
}
}  // namespace

Rgbw renderPixel(uint8_t pixel, uint32_t showMs) {
  const uint8_t scene = (showMs % kShowMs) / kSceneMs;
  const uint32_t ageMs = showMs % kSceneMs;
  constexpr uint32_t kFadeStartMs = kSceneMs - kFadeMs;
  Light light = kScenes[scene].draw(pixel, ageMs + kFadeMs);

  if (ageMs >= kFadeStartMs) {
    const uint32_t fadeMs = ageMs - kFadeStartMs;
    const Light next = kScenes[(scene + 1) % kSceneCount].draw(pixel, fadeMs);
    light = mix(light, next, ease(static_cast<float>(fadeMs) / kFadeMs));
  }

  return limitOutput(light);
}

const char* sceneName(uint32_t showMs) {
  return kScenes[(showMs % kShowMs) / kSceneMs].name;
}

Rgbw renderRainbowStrobe(uint8_t pixel, uint32_t showMs) {
  constexpr uint32_t kFlashMs = 120;

  if (showMs % kStrobePeriodMs >= kFlashMs) {
    return {0, 0, 0, 0};
  }

  const uint32_t flash = showMs / kStrobePeriodMs;
  return limitOutput(kRainbow[(pixel + flash) % kPixelCount]);
}

Rgbw renderSpiral(uint8_t pixel, uint32_t showMs) {
  const float turn = phase(showMs, kSpiralTurnMs);
  const float palettePosition = phase(showMs, kSpiralLoopMs) * kPixelCount;
  const uint8_t hue = static_cast<uint8_t>(palettePosition);
  const Light color = mix(kRainbow[hue], kRainbow[(hue + 1) % kPixelCount],
                          palettePosition - hue);

  // The core pulses just ahead of the head crossing the first outer pixel.
  float level;
  float white;
  if (pixel == 0) {
    const float pulse = wave(turn + 0.60f);
    level = 0.12f + 0.47f * pulse * pulse * pulse;
    white = 3 + 50 * pulse * pulse * pulse;
  } else {
    const float position = static_cast<float>(pixel - 1) / (kPixelCount - 1);
    const float head = wave(turn - position + 0.5f);
    const float tail = wave(turn - position + 0.70f);
    level = 0.05f + 0.72f * head * head * head + 0.23f * tail * tail;
    white = 13 * head * head * head;
  }

  return limitOutput({color.red * level, color.green * level, color.blue * level, white},
                     kSpiralChannelBudget);
}
