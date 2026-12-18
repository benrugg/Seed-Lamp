# Hardware

## On the bench — initial light prototype

| Part | Model / details | Status |
| --- | --- | --- |
| Microcontroller | Seeed Studio XIAO ESP32-C3, pre-soldered headers | On breadboard |
| Level shifter | Adafruit NeoPixel Driver BFF, product 5645 | Headers and Sig wire soldered; separate on breadboard |
| Light | Adafruit NeoPixel Jewel, product 2858; 7 RGBW pixels, warm white (~3000 K) | Three wires soldered; wired to breadboard |
| Power | Computer USB-C data cable initially; old Apple USB brick available for standalone tests | Use one 5V source; check brick label |
| Tools | Half-size solderless breadboard, jumpers, continuity multimeter, soldering iron | Breadboard tested |

The photos and user report establish assembly; they do not establish measured voltages or a successful powered test.

## Wiring — current intended circuit

Refer to the actual printed labels rather than specific breadboard row numbers, which change as boards move.

| From | To | Wire color |
| --- | --- | --- |
| XIAO VUSB (5V) | BFF 5V | Red |
| XIAO GND | BFF G / GND | Black |
| XIAO D3 (GPIO5) | BFF A3 | Yellow |
| Shared 5V | Jewel 5V/PWR | Red |
| Shared GND | Either Jewel GND | Black |
| BFF center Sig pad | Jewel Data In / DIN | Yellow |

```
USB 5V ── XIAO VUSB ──+── BFF 5V
                     +── Jewel 5V
XIAO GND ────────────+── BFF G
                     +── Jewel GND

XIAO D3 (GPIO5) ── BFF A3 ── [3.3V → 5V level shift] ── Sig ── Jewel DIN
```

- The BFF contains a 74AHCT125-family single-gate level shifter. Power and ground are shared; the BFF shifts the data signal, not the LED power supply. The default A3 jumper has not intentionally been altered.
- BFF 3V remains disconnected. Other header signals and the JST connector are unused.
- Jewel Data Out and its second GND pad are unused; both ground pads share ground.
- The BFF is designed to stack with the XIAO, not the Jewel. For now the boards are separate for troubleshooting.
- XIAO D3 is GPIO5, not GPIO3. Do not confuse board pin labels and chip GPIO numbers.
- NeoPixel library: 7 pixels, initially NEO_GRBW + NEO_KHZ800. Verify actual channel order by a low-brightness one-channel-at-a-time test; do not assume color behavior until observed.

## Before applying power

With USB and any other power source disconnected:

- [ ] Continuity: XIAO VUSB to Jewel 5V and BFF 5V.
- [ ] Continuity: XIAO GND to Jewel GND and BFF G.
- [ ] Continuity: XIAO D3 to BFF A3.
- [ ] Continuity: BFF Sig to Jewel DIN (not DOUT).
- [ ] No persistent short between 5V and GND or 5V and 3V3.
- [ ] Check adjacent solder joints for accidental bridges; some board pins can be naturally interconnected via components. Investigate unexpected readings.
- [ ] Inspect polarity, breadboard row alignment, and loose wire strands.

A brief continuity beep may be due to charging a capacitor; investigate persistent unexpected readings with a resistance measurement and by isolating sections. Do not use continuity mode on a powered circuit.

Start with low brightness (global brightness 32/255, one white channel only). USB supply capacity, the XIAO USB power path, breadboard contacts and wires all impose limits; do not infer a safe current from the wall adapter's rating alone. Don't enable full-brightness multi-channel white, add more pixels, or add other loads without reviewing current budget. If there is excessive heat, unusual smell or unstable power, disconnect promptly.

## On the bench — vibration prototype (E05)

| Part | Model / details | Status |
| --- | --- | --- |
| Vibration motor | [Adafruit #1201 — Vibrating Mini Motor Disc](https://www.adafruit.com/product/1201) | Purchased |
| Motor driver | [Adafruit #5648 — STEMMA MOSFET Driver](https://www.adafruit.com/product/5648) | Purchased |
| Cable | [Adafruit #3893 — STEMMA 3-pin male header cable](https://www.adafruit.com/product/3893) | Purchased |

| From | To | Wire color |
| --- | --- | --- |
| XIAO 3V3 | Driver V+ | STEMMA red |
| XIAO GND | Driver GND | STEMMA black |
| XIAO D1 (GPIO3) | Driver In | STEMMA white |
| Motor red lead | Driver screw terminal + | Motor red |
| Motor blue lead | Driver screw terminal − | Motor blue |

The vibration test uses D1 (GPIO3). The light test uses D3 (GPIO5) for the Jewel. The driver switches the motor's negative lead and includes a flyback diode. D1 supplies the PWM signal and the XIAO 3V3 rail supplies motor power. [XIAO pinout](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/#pin-multiplexing) · [Driver pinout](https://learn.adafruit.com/adafruit-mosfet-driver/pinouts)

The motor is rated for 2.5–3.8 V. Adafruit lists about 60 mA running at 3 V. Startup current and 3V3 behavior on this bench setup are unmeasured. With USB disconnected, check the five connections, screw-terminal grip, and that 3V3 and GND are free of shorts. Start with a dry, motor-only trial and stop if the XIAO resets or the supply sags. For ripple trials, couple the motor to the dry exterior of the vessel and keep the XIAO, driver, and wiring away from water.

See the [disc motor result](experiments.md#disc-motor-result) and [test setup](experiments.md#disc-motor-test-setup) for the E05 observations and serial controls.

## Later-stage inventory / proposed additions

Ben purchased initial prototyping supplies; exact model, rating and wiring of these additional parts have not been confirmed in the current conversation.

| Part | Intended function | Notes |
| --- | --- | --- |
| Seeed Studio MR24HPC1 24 GHz mmWave presence module | Presence, activity and possible distance-based response | Verify available telemetry, UART protocol, power and interface logic before connection |
| 2 mm to 2.54 mm adapter | Radar connection | Verify adapter pin mapping; do not assume wire colors |
| Small low-profile PIR | Low-power room-entry detection / potential wake trigger | Exact model and logic level TBD |
| Rechargeable battery and power system | Standalone operation | Future design; verify charge system, protected cell, voltage conversion, safe current, sleep/wake, isolation and backfeed prevention |

Do not assume the BFF provides a 5V boost converter. Battery voltage alone may not provide the same 5V rail as USB. Plan and measure the whole power system first, with a dry isolated prototype before integrating water.

## Manufacturer references

- [Seeed XIAO ESP32-C3 pinout and getting started](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/)
- [Adafruit Driver BFF product 5645](https://www.adafruit.com/product/5645)
- [BFF pinout and Sig pad](https://learn.adafruit.com/adafruit-neopixel-driver-bff/pinouts)
- [NeoPixel Jewel 2858](https://www.adafruit.com/product/2858)
- [Adafruit NeoPixel guide](https://learn.adafruit.com/adafruit-neopixel-uberguide)
- [MR24HPC1 radar guide](https://wiki.seeedstudio.com/Radar_MR24HPC1/)
