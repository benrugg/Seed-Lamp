#include <Arduino.h>
#include <stdlib.h>
#include <string.h>

constexpr uint8_t kMagnetPin = D2;  // GPIO4 on the XIAO ESP32-C3
constexpr uint32_t kPwmHz = 500;
constexpr uint8_t kPwmBits = 8;
constexpr uint32_t kMaxDuty = (1U << kPwmBits) - 1;
constexpr uint32_t kTapMs = 150;
constexpr uint32_t kHoldMs = 1500;
constexpr uint32_t kRampMs = 1250;  // Each rise and fall
constexpr uint32_t kPulseRunMs = 5000;
constexpr uint32_t kRestMs = 3000;
constexpr long kMaxPulseHz = 10;

enum class Mode { Off, Tap, Hold, Ramp, Pulse };

Mode mode = Mode::Off;
uint32_t startedMs = 0;
uint32_t durationMs = 0;
uint32_t stoppedMs = 0;
uint32_t pulseHz = 0;
uint32_t peakDuty = 0;
uint32_t appliedDuty = 0;
bool resting = false;
bool pwmReady = false;

void disablePwm() {
  pwmReady = false;
  pinMode(kMagnetPin, OUTPUT);
  digitalWrite(kMagnetPin, LOW);
}

void setDuty(uint32_t duty) {
  if (!pwmReady || duty == appliedDuty) {
    return;
  }
  if (!ledcWrite(kMagnetPin, duty)) {
    disablePwm();
    mode = Mode::Off;
    Serial.println("PWM failed. Output set low.");
    return;
  }
  appliedDuty = duty;
}

void stopMagnet() {
  if (mode != Mode::Off) {
    mode = Mode::Off;
    setDuty(0);
    stoppedMs = millis();
    resting = true;
  }
}

void printHelp() {
  Serial.println("tap <duty> | hold <duty> | ramp <duty> | pulse <duty> <Hz> | stop | help");
  Serial.printf("Duty: 1-100%% PWM. Pulse: 1-%ld Hz, half on / half off.\n", kMaxPulseHz);
}

long parseNumber(const char* token, long maximum) {
  if (!token) {
    return 0;
  }
  char* end = nullptr;
  const long value = strtol(token, &end, 10);
  return end != token && *end == '\0' && value >= 1 && value <= maximum ? value : 0;
}

void handleCommand(char* line) {
  const char* command = strtok(line, " \t");
  if (!command) {
    return;
  }

  const char* duty = strtok(nullptr, " \t");
  if (!duty && strcmp(command, "stop") == 0) {
    stopMagnet();
    Serial.println("Magnet off.");
    return;
  }
  if (!duty && strcmp(command, "help") == 0) {
    printHelp();
    return;
  }

  Mode nextMode = Mode::Off;
  uint32_t nextDurationMs = 0;
  long nextPulseHz = 0;
  if (strcmp(command, "tap") == 0) {
    nextMode = Mode::Tap;
    nextDurationMs = kTapMs;
  } else if (strcmp(command, "hold") == 0) {
    nextMode = Mode::Hold;
    nextDurationMs = kHoldMs;
  } else if (strcmp(command, "ramp") == 0) {
    nextMode = Mode::Ramp;
    nextDurationMs = 2 * kRampMs;
  } else if (strcmp(command, "pulse") == 0) {
    nextMode = Mode::Pulse;
    nextDurationMs = kPulseRunMs;
    nextPulseHz = parseNumber(strtok(nullptr, " \t"), kMaxPulseHz);
  }

  const long percent = parseNumber(duty, 100);
  if (nextMode == Mode::Off || !percent || (nextMode == Mode::Pulse && !nextPulseHz) ||
      strtok(nullptr, " \t")) {
    printHelp();
    return;
  }
  if (!pwmReady) {
    Serial.println("PWM unavailable. Magnet off.");
    return;
  }
  if (mode != Mode::Off) {
    Serial.println("Trial running. Send stop or wait for it to finish.");
    return;
  }
  if (resting) {
    Serial.println("Magnet resting. Try again after 3 seconds off.");
    return;
  }

  Serial.printf("%s at %ld%% PWM for %lu ms", command, percent,
                static_cast<unsigned long>(nextDurationMs));
  if (nextMode == Mode::Pulse) {
    Serial.printf(" (%ld Hz)", nextPulseHz);
  }
  Serial.println(".");
  peakDuty = (percent * kMaxDuty + 50) / 100;
  pulseHz = nextPulseHz;
  durationMs = nextDurationMs;
  startedMs = millis();
  mode = nextMode;
}

void readCommands() {
  static char line[32];
  static size_t length = 0;
  static bool discardLine = false;

  // Check the trial clock between serial batches, including during pasted input.
  for (size_t count = 0; count < sizeof(line) && Serial.available(); ++count) {
    const int byte = Serial.read();
    if (byte == '\n' || byte == '\r') {
      if (discardLine) {
        Serial.println("Invalid input. Send help for commands.");
      } else if (length > 0) {
        line[length] = '\0';
        handleCommand(line);
      }
      length = 0;
      discardLine = false;
    } else if (byte == '\0' || length == sizeof(line) - 1) {
      discardLine = true;
    } else if (!discardLine) {
      line[length++] = static_cast<char>(byte);
    }
  }
}

uint32_t patternDuty(uint32_t elapsedMs) {
  if (mode == Mode::Ramp) {
    const uint32_t height = elapsedMs < kRampMs ? elapsedMs : 2 * kRampMs - elapsedMs;
    return peakDuty * height / kRampMs;
  }
  if (mode == Mode::Pulse) {
    // Scale elapsed time so every integer rate completes exactly Hz cycles per second.
    return (elapsedMs * pulseHz) % 1000 < 500 ? peakDuty : 0;
  }
  return peakDuty;
}

void updateTrial() {
  const uint32_t now = millis();
  if (resting && now - stoppedMs >= kRestMs) {
    resting = false;
  }
  if (mode == Mode::Off) {
    return;
  }

  const uint32_t elapsedMs = now - startedMs;
  if (elapsedMs >= durationMs) {
    stopMagnet();
    Serial.println("Trial complete. Magnet off.");
    return;
  }
  setDuty(patternDuty(elapsedMs));
}

void setup() {
  disablePwm();
  Serial.begin(115200);

  pwmReady = ledcAttach(kMagnetPin, kPwmHz, kPwmBits) && ledcWrite(kMagnetPin, 0);
  if (pwmReady) {
    Serial.println("Single electromagnet test on D2. Magnet off.");
    printHelp();
  } else {
    disablePwm();
    Serial.println("PWM setup failed. Output set low.");
  }
}

void loop() {
  updateTrial();
  readCommands();
}
