#include <Adafruit_NeoPixel.h>
#include <math.h>

// On the XIAO ESP32-C3, D3 is GPIO5. The BFF accepts this signal at A3.
constexpr uint8_t kDataPin = 5;
constexpr uint16_t kPixelCount = 7;
constexpr uint8_t kDimWhite = 28;
constexpr uint8_t kPeakWhite = 128;  // About 50% duty on the white emitter alone.
constexpr uint32_t kFrameMs = 20;
constexpr uint32_t kBreathMs = 13000;
constexpr uint32_t kDriftMs = 21000;
constexpr uint32_t kRepeatMs = 273000;  // Common multiple of both periods.

Adafruit_NeoPixel pixels(kPixelCount, kDataPin, NEO_GRBW + NEO_KHZ800);
uint32_t lastFrameMs = 0;
uint32_t patternMs = 0;

float breath(uint32_t timeMs, uint32_t periodMs) {
  constexpr float kTwoPi = 6.2831853f;
  const float phase = static_cast<float>(timeMs % periodMs) / periodMs;
  return 0.5f * (1.0f - cosf(kTwoPi * phase));
}

void setup() {
  Serial.begin(115200);
  pixels.begin();
  pixels.fill(pixels.Color(0, 0, 0, kDimWhite));
  pixels.show();
  lastFrameMs = millis();
  Serial.println("E03: slow warm-white breathing");
}

void loop() {
  const uint32_t now = millis();
  const uint32_t elapsedMs = now - lastFrameMs;
  if (elapsedMs < kFrameMs) {
    return;
  }
  lastFrameMs = now;
  patternMs = (patternMs + elapsedMs % kRepeatMs) % kRepeatMs;

  // The slower wave softens some crests and deepens others.
  const float glow = 0.78f * breath(patternMs, kBreathMs)
                   + 0.22f * breath(patternMs, kDriftMs);
  const uint8_t white = lroundf(kDimWhite + (kPeakWhite - kDimWhite) * glow);
  pixels.fill(pixels.Color(0, 0, 0, white));
  pixels.show();
}
