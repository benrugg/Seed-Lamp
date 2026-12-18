#include <Arduino.h>
#include <stdlib.h>
#include <string.h>

constexpr uint8_t kMotorPin = D1;  // GPIO3 on the XIAO ESP32-C3
constexpr uint32_t kPwmHz = 500;
constexpr uint8_t kPwmBits = 8;
constexpr uint32_t kMaxDuty = (1U << kPwmBits) - 1;
constexpr uint32_t kRunMs = 12000;
constexpr uint32_t kRampMs = 2000;  // Each rise and fall
constexpr uint32_t kRampRestMs = 2000;
constexpr uint32_t kPulseOnMs = 250;
constexpr uint32_t kPulsePeriodMs = 1000;

enum class Mode { Off, Hold, Ramp, Pulse };

Mode mode = Mode::Off;
uint32_t startedMs = 0;
uint32_t peakDuty = 0;
uint32_t appliedDuty = 0;
bool pwmReady = false;

void setDuty(uint32_t duty) {
  if (pwmReady && duty != appliedDuty) {
    ledcWrite(kMotorPin, duty);
    appliedDuty = duty;
  }
}

void stopMotor() {
  mode = Mode::Off;
  setDuty(0);
}

void printHelp() {
  Serial.println("hold <0-100> | ramp <0-100> | pulse <0-100> | stop | help");
}

void handleCommand(char* line) {
  const char* command = strtok(line, " \t");
  if (!command) {
    return;
  }

  const char* intensity = strtok(nullptr, " \t");
  if (!intensity && strcmp(command, "stop") == 0) {
    stopMotor();
    Serial.println("Motor off.");
    return;
  }
  if (!intensity && strcmp(command, "help") == 0) {
    printHelp();
    return;
  }

  Mode nextMode = Mode::Off;
  if (strcmp(command, "hold") == 0) {
    nextMode = Mode::Hold;
  } else if (strcmp(command, "ramp") == 0) {
    nextMode = Mode::Ramp;
  } else if (strcmp(command, "pulse") == 0) {
    nextMode = Mode::Pulse;
  }

  char* end = nullptr;
  const long percent = intensity ? strtol(intensity, &end, 10) : -1;
  if (nextMode == Mode::Off || !intensity || end == intensity || *end != '\0' ||
      percent < 0 || percent > 100 || strtok(nullptr, " \t")) {
    printHelp();
    return;
  }
  if (!pwmReady) {
    Serial.println("PWM setup failed. Motor off.");
    return;
  }
  if (percent == 0) {
    stopMotor();
    Serial.println("Motor off.");
    return;
  }

  peakDuty = (percent * kMaxDuty + 50) / 100;
  mode = nextMode;
  startedMs = millis();
  Serial.printf("%s at %ld%% duty for %lu seconds.\n", command, percent, kRunMs / 1000UL);
}

void readCommands() {
  static char line[32];
  static size_t length = 0;
  static bool overflow = false;

  while (Serial.available()) {
    const int incoming = Serial.read();
    if (incoming == '\n' || incoming == '\r') {
      if (overflow) {
        printHelp();
      } else if (length > 0) {
        line[length] = '\0';
        handleCommand(line);
      }
      length = 0;
      overflow = false;
    } else if (length < sizeof(line) - 1) {
      line[length++] = static_cast<char>(incoming);
    } else {
      overflow = true;
    }
  }
}

uint32_t patternDuty(uint32_t elapsedMs) {
  if (mode == Mode::Ramp) {
    const uint32_t phaseMs = elapsedMs % (2 * kRampMs + kRampRestMs);
    if (phaseMs < kRampMs) {
      return peakDuty * phaseMs / kRampMs;
    }
    if (phaseMs < 2 * kRampMs) {
      return peakDuty * (2 * kRampMs - phaseMs) / kRampMs;
    }
    return 0;
  }
  if (mode == Mode::Pulse) {
    return elapsedMs % kPulsePeriodMs < kPulseOnMs ? peakDuty : 0;
  }
  return peakDuty;
}

void setup() {
  pinMode(kMotorPin, OUTPUT);
  digitalWrite(kMotorPin, LOW);
  Serial.begin(115200);

  pwmReady = ledcAttach(kMotorPin, kPwmHz, kPwmBits);
  if (pwmReady) {
    ledcWrite(kMotorPin, 0);
    printHelp();
  } else {
    Serial.println("PWM setup failed. Motor off.");
  }
}

void loop() {
  readCommands();
  if (mode == Mode::Off) {
    return;
  }

  const uint32_t elapsedMs = millis() - startedMs;
  if (elapsedMs >= kRunMs) {
    stopMotor();
    Serial.println("Trial complete. Motor off.");
    return;
  }

  setDuty(patternDuty(elapsedMs));
}
