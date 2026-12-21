# Interactive lamp

A small sculptural ambient light that may respond to a person's presence, proximity and activity with gently changing warm light and moving patterns created by water. This is a creative exploration for enjoyment, not a commercial product.

## Current bench results

- The initial warm-white test passed. The lighting sketch now runs the E09 spiral, which Ben tested through water-filled ornaments.
- The PWM disc motor responded to steady drive, ramps, and pulses. Its motion was too small and fast to produce visible ripples in the ornament. Manual testing established a target of about 5–10 mm of bulb travel at 4–5 Hz. The [next prototypes](docs/experiments.md#bulb-motion-target-and-prototypes) will try contactless electromagnets, a servo and fishing line, and a linked mini solenoid.

See the [experiment log](docs/experiments.md) for bench observations and [hardware inventory](docs/hardware-inventory.md) for parts and wiring.

## Project layout

| Path | Purpose |
| --- | --- |
| [src/light_test/](src/light_test/) | Initial NeoPixel lighting prototype and subsequent lighting patterns. The active effect is the E09 spiral. |
| [src/vibration_test/](src/vibration_test/) | Standalone E05 disc-motor test with [serial controls](docs/experiments.md#disc-motor-test-setup). |
| [src/electromagnet_test/](src/electromagnet_test/) | Standalone D2 single-magnet test with [serial controls](docs/experiments.md#e10--single-electromagnet). |
| [docs/](docs/) | Hardware, experiment results, and artistic direction. |
| [AGENTS.md](AGENTS.md) | Working instructions for Codex. |

Each sketch folder contains an entry point named after the folder and its own Arduino CLI profile. Choose the sketch for the test you want to run.

## Development workflow (on Ben's local Mac)

Use Arduino CLI, not PlatformIO. No IDE needed. Run commands from the repository root.

If Arduino CLI is not installed and Homebrew is available:

```sh
brew install arduino-cli
arduino-cli version
```

Install the official Espressif board index and ESP32 core for board discovery.

```sh
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32@3.3.12 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli board details --fqbn esp32:esp32:XIAO_ESP32C3
```

Build the sketch you want from the repository root.

```sh
arduino-cli compile --profile xiao src/light_test
arduino-cli compile --profile xiao src/vibration_test
arduino-cli compile --profile xiao src/electromagnet_test
```

All profiles pin Espressif Arduino core 3.3.12 for the XIAO ESP32-C3. The light test profile also pins Adafruit NeoPixel 1.15.3. Arduino CLI can fetch profile dependencies as needed. If a pinned version or board identifier is unavailable, inspect the package index/board list, choose a compatible stable version, and update the profile. Do not substitute a generic ESP32 board silently.

After Ben checks wiring and connects a data-capable USB cable:

```sh
arduino-cli board list
```

Select the actual XIAO port (on macOS often /dev/cu.usbmodem\*). Do not guess if several devices are present. Close other serial monitors before upload.

```sh
# Replace the example path with the discovered port.
PORT=/dev/cu.usbmodemXXXX
# Set SKETCH=src/vibration_test for the motor experiment.
SKETCH=src/light_test
arduino-cli upload --profile xiao --port "$PORT" "$SKETCH"
arduino-cli monitor --fqbn esp32:esp32:XIAO_ESP32C3 --port "$PORT" --config baudrate=115200
```

If upload/serial discovery fails, check the cable, board selection, port, and Seeed's documented BOOT/RESET procedure. Native USB serial behavior depends on the board/core configuration; missing serial output alone does not prove firmware failed. The light test can run from a USB wall supply. The vibration test takes commands over USB serial.

## References

- [Arduino CLI documentation](https://docs.arduino.cc/arduino-cli/)
- [Arduino CLI build profiles](https://arduino.github.io/arduino-cli/latest/sketch-project-file/)
- [Espressif Arduino core installation](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
- [Seeed XIAO ESP32-C3 getting started](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/)
