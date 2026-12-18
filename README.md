# Interactive lamp

A small sculptural ambient light that may respond to a person's presence, proximity and activity with gently changing warm light and moving patterns created by water. This is a creative exploration for enjoyment, not a commercial product.

## Where we left off — December 17, 2026

- Breadboard continuity checked by Ben.
- Seeed Studio XIAO ESP32-C3, Adafruit NeoPixel Driver BFF, and seven-pixel warm-white RGBW NeoPixel Jewel assembled separately on a breadboard.
- BFF headers and Jewel wires soldered; the last wiring photograph appeared consistent with the intended wiring. Final end-to-end continuity and short-check results have not been individually recorded.
- Next: confirm power-off checks, then compile/upload the first low-brightness warm-white test.
- No firmware has been confirmed as uploaded or tested yet. Motion sensors, vibration and battery power are future experiments.

## Project layout

```
AGENTS.md                 Working instructions for Codex
README.md                 This overview and development workflow
docs/
  artistic-concept.md     Creative direction and open questions
  hardware.md             Hardware inventory, wiring, and precautions
  experiments.md          Experiment roadmap and observation log
firmware/
  firmware.ino           Minimal first-light sketch
  sketch.yaml             Arduino CLI build profile
.gitignore
```

## Development workflow (on Ben's local Mac)

Use Arduino CLI, not PlatformIO. No IDE needed. Run commands from the repository root.

If Arduino CLI is not installed and Homebrew is available:
```sh
brew install arduino-cli
arduino-cli version
```

Install/confirm the official Espressif board index and core for board discovery. The initial pinned versions in the sketch profile are proposed versions, not locally tested.

```sh
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32@3.3.12 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli board details --fqbn esp32:esp32:XIAO_ESP32C3
arduino-cli compile --profile xiao firmware
```

The profile defines the board/core and NeoPixel library; Arduino CLI can fetch profile dependencies as needed. If a pinned version or board identifier is unavailable, inspect the package index/board list, choose a compatible stable version, and update the profile. Do not substitute a generic ESP32 board silently.

After Ben checks wiring and connects a data-capable USB cable:
```sh
arduino-cli board list
```

Select the actual XIAO port (on macOS often /dev/cu.usbmodem*). Do not guess if several devices are present. Close other serial monitors before upload.

```sh
# Replace the example path with the discovered port.
PORT=/dev/cu.usbmodemXXXX
arduino-cli upload --profile xiao --port "$PORT" firmware
arduino-cli monitor --fqbn esp32:esp32:XIAO_ESP32C3 --port "$PORT" --config baudrate=115200
```

If upload/serial discovery fails, check the cable, board selection, port, and Seeed's documented BOOT/RESET procedure. Native USB serial behavior depends on the board/core configuration; missing serial output alone does not prove firmware failed. The sketch never waits for a serial connection, so it can run from a USB wall supply afterward.

## First conversation in Codex

> Read AGENTS.md and the project docs. We're ready for the first lighting experiment (E01). Help me confirm the local Arduino CLI setup and compile the included sketch for my XIAO ESP32-C3. Once I confirm the wiring and connect the board, upload it and help me verify that all seven white LEDs light up gently. Keep it simple.

## References

- [Arduino CLI documentation](https://docs.arduino.cc/arduino-cli/)
- [Arduino CLI build profiles](https://arduino.github.io/arduino-cli/latest/sketch-project-file/)
- [Espressif Arduino core installation](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
- [Seeed XIAO ESP32-C3 getting started](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/)
# Seed-Lamp
