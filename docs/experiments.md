# Studio experiments

The sequence is a suggestion, not a deadline. Do one experiment at a time, keep power within known limits, and let discoveries guide the next one.

| ID | Experiment | State |
| --- | --- | --- |
| E00 | Breadboard, solder and wire initial circuit | Assembled; breadboard tested; final electrical checks not recorded |
| E01 | First warm-white light | Passed; NeoPixel Jewel lit at about 12% brightness |
| E02 | Test each RGBW channel separately | Planned |
| E03 | Gentle fades and breathing | Planned |
| E04 | Subtle color mixing and individual pixel patterns | Planned |
| E05 | Light through water and mechanical rippling | Idea |
| E06 | Radar telemetry and motion mapping | Idea |
| E07 | Presence wake/sleep and power budget | Idea |

## E01 — First light

Goal: confirm communication and see the independent warm-white light on all seven pixels.

- Check the wiring and power-off continuity in hardware.md.
- Compile the supplied firmware for the verified XIAO ESP32-C3 board profile.
- Connect using a USB data cable; identify the correct port, then upload.
- Sketch initializes all pixels to off, then lights all seven white channels with global brightness 32/255 (about 12.5% digital scale, not necessarily perceived brightness).
- Observe: Are all seven lit? Is the hue a consistent warm white? Are there flickers, glitches or unusually hot components?
- If no light, check whether upload succeeded, power at the Jewel, common ground, DIN vs DOUT, D3/GPIO5 mapping, A3 jumper and Sig path. Disconnect power before changing wiring.
- Record whether it worked; if not, record actual symptoms and what fixed them. Do not mark complete solely because compilation/upload succeeded.

## E02 — Channel identification

Light each channel independently (red, green, blue, white) at low brightness, with black between steps. Confirm expected order and whether all seven pixels respond. If colors are swapped, verify color order before changing the library configuration.

## E03 — How light moves

Try a very slow breathing effect on warm white alone. Explore different periods, minimum brightness, dwell times and curves. A smooth perceptual change is more important than linear PWM. Add time-based (millis) animation when useful; keep it simple. Test in a dim room with some diffusion.

## E04 — Color and spatial character

Explore small amounts of amber, muted red or cool blue mixed into warm white, then independent pixel patterns, gentle offsets and organic variation. Compare against pure warm white. Prefer one change at a time, within the current budget. Judge the effect through intended materials rather than staring directly at the LEDs.

## E05 — Optical and vibration tests

First test how light behaves through/against still water with dry, electrically separate electronics. Then manually create ripples and compare the patterns. Only after that, prototype motor drive and mechanical coupling safely. Observe noise, resonance, ripple decay, stability and optical character.

## E06 — Sensing

Read raw MR24HPC1 telemetry before connecting it to artistic behavior. Learn the range, update frequency, motion/presence values, noise and latency in the actual room. Verify whether distance and motion energy are exposed in useful form. Smooth and map only the signals that add something aesthetically; test each influence independently before combining.

## E07 — Power and resting behavior

Measure current in each state before selecting a battery. Evaluate PIR wake detection, radar latency and whether switching radar power actually makes sense. Consider LEDs' idle draw, regulator losses and charge/boost requirements. Avoid choosing cell size or architecture before measurements.

## Observation log

### 2026-12-17 — bench assembly
- Ben confirmed breadboard continuity and reported soldering and wiring the initial three boards.
- Last wiring photo was visually reviewed, with no obvious discrepancy reported. Final continuity/short-check outcomes not recorded.
- The LEDs had yet to be tested at this stage.

### E01 — First light result
- Ben confirmed that the wiring worked and the NeoPixel Jewel lit at about 12% brightness.
- All seven pixels glowed evenly in warm white. Ben observed no flicker or unusual warmth in any component.

### Next entry (fill in after experiment)
- Date / experiment:
- Firmware commit or version:
- Parameters:
- Actual behavior (including problems):
- Aesthetic impression:
- Next small experiment:
