# Studio experiments

The sequence is a suggestion, not a deadline. Do one experiment at a time, keep power within known limits, and let discoveries guide the next one.

| ID | Experiment | State |
| --- | --- | --- |
| E00 | Breadboard, solder and wire initial circuit | Assembled; breadboard tested; final electrical checks not recorded |
| E01 | First warm-white light | Passed; NeoPixel Jewel lit at about 12% brightness |
| E02 | Test each RGBW channel separately | Skipped for now |
| E03 | Gentle fades and breathing | Complete; slow, subtle warm-white animation verified on the lamp |
| E04 | Warm-white and holiday color patterns | Complete; visual check passed |
| E05 | Light through water and mechanical rippling | Water optics and disc motor tested. Manual motion target established. Three actuator prototypes planned. |
| E06 | Radar telemetry and motion mapping | Idea |
| E07 | Presence wake/sleep and power budget | Idea |
| E08 | Rainbow strobe | Uploaded for a bench trial; superseded by E09 on the lamp |
| E09 | Fast spiral with a slow color sweep | Visual check passed; water softens the spiral into flowing color |
| E10 | Single electromagnet | Bench test passed. Full drive was quiet, and 4 Hz pulses were the most promising. |

## E01 — First light

Goal: confirm communication and see the independent warm-white light on all seven pixels.

- Check the wiring and [power-off continuity](hardware-inventory.md#before-applying-power).
- Compile the supplied firmware for the verified XIAO ESP32-C3 board profile.
- Connect using a USB data cable; identify the correct port, then upload.
- Sketch initializes all pixels to off, then lights all seven white channels with global brightness 32/255 (about 12.5% digital scale, not necessarily perceived brightness).
- Observe: Are all seven lit? Is the hue a consistent warm white? Are there flickers, glitches or unusually hot components?
- If no light, check whether upload succeeded, power at the Jewel, common ground, DIN vs DOUT, D3/GPIO5 mapping, A3 jumper and Sig path. Disconnect power before changing wiring.
- Record whether it worked; if not, record actual symptoms and what fixed them. Do not mark complete solely because compilation/upload succeeded.

## E02 — Channel identification

Light each channel independently (red, green, blue, white) at low brightness, with black between steps. Confirm expected order and whether all seven pixels respond. If colors are swapped, verify color order before changing the library configuration.

## E03 — How light moves

All seven pixels breathe together in warm white. A 13-second fade blends with a softer 21-second fade so the peaks vary. The white channel ranges from 28 to 128 out of 255, with RGB channels off. The USB current has not been measured.

Try it in a dim room with some diffusion. Check whether the rise and fall feel natural and whether the dimmest glow is still visible through the material.

## E04 — Color and spatial character

Five scenes loop every 70 seconds, with a 2.5-second crossfade into each scene. The dedicated warm-white emitter stays lit throughout.

- **Candlelight** — Amber and warm white breathe at different speeds across the Jewel.
- **Garland** — Cranberry and evergreen trade places around a gold center.
- **Tinsel** — A soft gold crest and a trailing glint circle the outer pixels.
- **Winter Sky** — Cool blue deepens between staggered warm-white shimmers.
- **Ornaments** — Garnet, champagne, spruce, plum, sapphire, and copper pulse at staggered times around a warm center.

The sketch compiled for the XIAO ESP32-C3 with the existing profile. A software check across a full loop verified that each pixel's combined RGBW drive stayed within the E03 white-only ceiling of 128 out of 255. Ben confirmed the colors and patterns looked great on the lamp. USB current was not measured. The Jewel's data order starts at the center and continues around the outer ring. [Adafruit Jewel layout](https://forums.adafruit.com/viewtopic.php?t=205913)

Try one full loop with diffusion and see which scenes feel most like the lamp. The serial monitor prints scene names at 115200 baud.

## E05 — Optical and vibration tests

### Water optics — bench findings

Ben shone the [E09 spiral](#e09--fast-spiral-with-a-slow-color-sweep) through a small, clear plastic Christmas ornament at several water levels. The projection already looked great.

- **Water level matters.** Changing the fill made a big difference to the spread of the refracted light. Ben suspects the width of the bulb at the waterline may help explain the change; the mechanism is still open.
- **LED-to-bulb spacing may be the stronger control.** Bringing the LEDs close to the bulb and water spread the beam widely. Moving them farther away made it much narrower. The vertical gap may be a useful way to tune the beam in the finished lamp.
- **The water softens the animation.** The spiral was hard to recognize as a shape in the projection, but its shifting colors and variations in light were enjoyable. Even a bold LED pattern can read as subtle once projected through water.
- **Tapping the ornament produced too little change.** The manual test did not create the visible shifts in the caustic patterns Ben was picturing.

### Ornament shape follow-up

Ben tried a second plastic ornament shaped like an old jumbo Christmas light, with a pointed, roughly conical profile. Filled about halfway with water, it produced a bright, ball-lightning-like effect in the center, surrounded by broad, diffuse caustics. The projection looked less like a recognizable pattern and more like organic moving light, which Ben liked.

Bulb shape is another variable for the finished lamp. Compare the rounded and pointed ornaments at similar fill levels, with LED spacing and animation held steady, to see which parts of the effect carry over.

#### 2026-12-21 — Current prototype vessel

Ben reports that the clear jumbo Christmas-light-shaped ornament gives a much better refraction pattern than the spherical ornament. It cost about $1 at a hobby store, is fairly large (see the Apple Magic Mouse for scale), and has several possible suspension configurations for experimenting with water motion. It is the preferred vessel for now; it could also turn out to work for the finished piece, but that is not a design commitment.

The decorative screw-thread cap is not a real threaded bulb socket. It pulls off, revealing a clear plastic neck and a spring-wire retaining/hanging mechanism inside the cap. Ben sees an annular space between the neck and the inside of the cap that could accommodate a magnetically attractable metal collar without changing the visible body of the bulb. No dimensions have been measured yet.

Reference photos (originals saved in ChatGPT):

- [IMG_3621.webp — assembled ornament beside Apple Magic Mouse](https://chatgpt.com/library?file_id=libfile_0d0360f7bd908191b19814d07754034f&account_id=b3949f3f-e30d-4f6d-9e7f-3cce6ae1bc1b)
- [IMG_3622.webp — detached cap, spring-wire retainer and plastic neck](https://chatgpt.com/library?file_id=libfile_284abc2c16688191981658cd404f32cc&account_id=b3949f3f-e30d-4f6d-9e7f-3cce6ae1bc1b)

See the [three-magnet target plan](#three-magnet-metal-target) for using this ornament as the next mechanical prototype.

### Brightness follow-up

Ben liked the projection but found it dim. The brighter E09 build doubles the spiral's LED drive while keeping each pixel at or below one full channel's worth of combined RGBW output. It was built and uploaded on the existing USB setup. Ben confirmed the new version looks brighter and chose to keep this setting for now. Actual USB current remains unmeasured.

A software sweep estimated the brightest frame at about 67 mA of emitter drive, up from about 33 mA, using 20 mA per full channel. This omits pixel logic and the XIAO. Adafruit's conservative all-channels estimate is 80 mA per RGBW pixel, or 560 mA for the Jewel before the XIAO. For that load, use a regulated 5 V supply rated for at least 1 A directly on the Jewel, with a shared ground and separate +5 V rails if the XIAO stays on Mac USB. Size any future motor separately. [Adafruit RGBW power estimates](https://learn.adafruit.com/introducing-feather-rp2040-scorpio/powering-scorpio-neopixel-projects) · [NeoPixel power wiring](https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels) · [XIAO power pins](https://wiki.seeedstudio.com/XIAO_ESP32C3_Getting_Started/#power-pins)

### Disc motor result

Ben tested the Adafruit #1201 disc motor on the water-filled ornament. The PWM controls worked as intended. Steady intensity, gradual ramps, and rhythmic pulses all worked, but the disc produced only tiny, rapid vibrations and essentially no visible ripples.

### Bulb-motion target and prototypes

In a follow-up manual test, Ben found that approximately **5–10 mm of bulb travel at 4–5 Hz** gave the desired movement. Use that as the target for the three planned prototypes.

1. **Contactless electromagnetic drive.** Try the KS0320 modules, potentially with two opposing electromagnets.
2. **Micro servo.** Use a fishing-line linkage to pull the bulb and a spring to return it.
3. **Mini push-pull solenoid.** Couple the solenoid to the bulb mechanically and try a linkage that amplifies its 3 mm stroke if needed.

Quiet operation and minimal visible hardware remain priorities. Compare the visible water motion, audible noise, and how much hardware is visible near the bulb. See the [actuator inventory and wiring plan](hardware-inventory.md#bulb-motion-actuator-prototypes).

### Disc motor test setup

Use the standalone [vibration test sketch](../src/vibration_test/vibration_test.ino) and the [E05 wiring](hardware-inventory.md#on-the-bench--vibration-prototype-e05). The sketch leaves the motor off at boot. It runs from USB serial independently of the lighting and sensors.

With the wiring checked and the XIAO port identified, run from the repository root. Set `PORT` to the actual XIAO port from `arduino-cli board list`.

```sh
arduino-cli compile --profile xiao src/vibration_test
arduino-cli upload --profile xiao --port "$PORT" src/vibration_test
arduino-cli monitor --fqbn esp32:esp32:XIAO_ESP32C3 --port "$PORT" --config baudrate=115200
```

Send a command followed by Enter. The number is steady or peak PWM duty in percent (0–100). Each trial stops after 12 seconds.

| Example | Behavior |
| --- | --- |
| `hold 50` | Steady vibration at 50% duty |
| `ramp 70` | 2 seconds up to 70%, 2 seconds down, then 2 seconds off. Repeats twice total |
| `pulse 70` | 250 ms at 70% duty followed by 750 ms off, once per second |
| `stop` | Stop immediately |
| `help` | Show commands |

Start with `hold 50` on the dry bench. Step the duty up if the disc stays still, and note the lowest duty that reliably starts it. Duty is a control setting and its relationship to actual vibration depends on the motor and mounting. Compare ramps and pulses at the same peak duty. For the water trial, take a still-water baseline with `stop`, and keep the fill level, vessel position, and any independent illumination fixed. Note how the mounting affects ripple visibility, settling time, and noise.

## E06 — Sensing

Read raw MR24HPC1 telemetry before connecting it to artistic behavior. Learn the range, update frequency, motion/presence values, noise and latency in the actual room. Verify whether distance and motion energy are exposed in useful form. Smooth and map only the signals that add something aesthetically; test each influence independently before combining.

## E07 — Power and resting behavior

Measure current in each state before selecting a battery. Evaluate PIR wake detection, radar latency and whether switching radar power actually makes sense. Consider LEDs' idle draw, regulator losses and charge/boost requirements. Avoid choosing cell size or architecture before measurements.

## E08 — Rainbow strobe

A standalone experiment on the seven-pixel Jewel. All seven rainbow colors flash together for 120 ms, followed by 380 ms of black. The colors advance one pixel on each flash, repeating every 3.5 seconds. The dedicated white channel is off and the combined RGB drive stays within the E04 cap.

Built for the XIAO ESP32-C3 and uploaded over USB. The flasher verified the write. A software check verified the palette, blackout timing, and output cap across a full loop. In [the light test sketch](../src/light_test/light_test.ino), set `kEffect` to `kRainbowStrobe` to restore this experiment or `kHolidayShow` to restore E04, then upload.

## E09 — Fast spiral with a slow color sweep

The center pulses just ahead of a bright head and a softer trailing glow circling the six outer pixels. The head makes one turn every 960 ms, while the color blends through the rainbow over 24 seconds. The initial upload used the E04 RGBW drive cap. The [brightness follow-up](#brightness-follow-up) raises it for the spiral only.

The XIAO build and verified USB upload succeeded. A software check verified 25 turns across a full color cycle and checked the output cap. Ben liked the spiral on the lamp and found the stronger movement fun and easy to see. The spiral remains the active pattern. In the [E05 water test](#e05--optical-and-vibration-tests), it produced appealing changes in color and light even when the spiral shape itself was hard to read. A variation is still a candidate for the finished lamp.

## E10 — Single electromagnet

The [bench sketch](../src/electromagnet_test/electromagnet_test.ino) drives one active-high Keyestudio KS0320 on XIAO D2 (GPIO4). Use the [actuator wiring and 3.3 V signal checks](hardware-inventory.md#actuator-power-and-control) before energizing the module. Start with a dry bench and a small steel target that can move freely.

From the repository root, set `PORT` to the XIAO port shown by `arduino-cli board list`.

```sh
arduino-cli compile --profile xiao src/electromagnet_test
arduino-cli upload --profile xiao --port "$PORT" src/electromagnet_test
arduino-cli monitor --fqbn esp32:esp32:XIAO_ESP32C3 --port "$PORT" --config baudrate=115200
```

Send a command followed by Enter. The output starts off and returns to zero when a trial ends. There are three seconds off between trials, including after `stop`. Duty is 1–100% at a 500 Hz PWM carrier. The force at a given duty depends on the target and gap.

| Example | What to look for |
| --- | --- |
| `tap 30` | One 150 ms pull. Increase duty in steps at a fixed gap to find repeatable pull and release. |
| `hold 50` | 1.5 seconds of steady drive. Compare pull at two duties with the target starting at the same gap. |
| `ramp 70` | 1.25 seconds up to 70%, then 1.25 seconds down. Watch for when the target starts moving and when it releases. |
| `pulse 60 4` | Five seconds of 4 Hz pulls, with 125 ms on and 125 ms off per cycle. Try 4 and 5 Hz at the same duty and compare travel, visible ripples, and noise. Pulse rates from 1 to 10 Hz are supported. |
| `stop` / `help` | End the trial or list the commands. |

### Single-magnet result

The sketch compiled for the XIAO ESP32-C3 with Arduino-ESP32 3.3.12. USB flash verification passed, and the running sketch answered `help` over serial. Ben then tested one KS0320 on D2.

- PWM below 100% produced audible noise at the sketch's 500 Hz carrier. At 100%, the magnet was silent to Ben while energized. Use full drive during each pulse in the next trial.
- At full drive, the magnet began attracting the bench target from about **¼ inch (6 mm)** away. The bulb mount needs to keep its metal target close enough to the magnet while allowing the bulb to move and release. The useful gap with the bulb and its eventual target is still unknown.
- Pulsing was the most promising mode, and **4 Hz** worked well. Use `pulse 100 4` as the single-magnet baseline.

### Next trial — Three magnets around the bulb

Set up the separate 5 V actuator supply and its connector, then arrange all three KS0320 modules in a circle around the bulb's mounting ring. Try a magnetically attractable metal target inside the ring where the bulb will meet the lamp top. The target material, shape, and attachment are open decisions, as is the mount that will let the bulb move and return within the short working gap.

Start with full-power pulses and the 4 Hz bench result as the reference. Compare rotating the pull around the ring in sequence with an irregular firing order. Observe bulb travel, release between pulls, visible ripples, and sound while keeping the mount and gap fixed between comparisons.

#### Three-magnet metal target

Ben's first choice is a removable steel washer or ring slipped over the ornament's plastic neck and hidden inside the decorative cap. If no suitable washer fits, his fallback is to glue six or more small steel slugs around the outside of the plastic neck. Both are prototype options, not final design decisions.

Before buying parts or gluing anything:

- Check whether the existing decorative cap itself is attracted strongly by a small permanent magnet; its metal composition is unknown. If it already offers a useful target, try it first.
- Measure the maximum neck outside diameter (including any lip it must pass over), minimum cap inside diameter, and available axial height. Check clearance for the spring-wire retainer and make sure the cap remains securely attached with the target installed.
- Look for a plain or zinc-plated low-carbon steel flat washer, shim washer or spacer ring with the right inner/outer diameters and thickness. If the available space is primarily a radial gap, a short steel sleeve or thin steel strip formed into a collar may fit better than a flat washer. Avoid assuming stainless steel, aluminum or brass will work; screen the actual parts with a magnet.
- For discrete targets, consider small low-carbon steel discs (magnet strike plates/keeper discs), flat washers, or short steel tabs placed evenly around the neck. Six targets spaced 60° apart give three equally spaced electromagnets multiple possible target positions; for a fixed orientation, three aligned tabs may suffice. Compare the continuous collar and discrete targets by pull strength, added weight, gap and ease of release. For side-on poles, a taller collar or tab facing each pole may couple better than the thin edge of a flat washer.
- Keep the light path through the opening clear and the spring-wire mechanism functional. Prefer reversible fitting first; if gluing, keep pieces securely attached and verify adhesive compatibility with the clear plastic. Test the loaded suspension dry, with a catch/support under it, before adding water; keep the electrical hardware isolated from water.

The three-module trial awaits the separate 5 V supply connection and verified wiring. Test one magnet with the fitted target before running all three; the earlier 6 mm attraction distance was for a different bench target and is not a measured working gap for this ornament. No ring or slug arrangement has been tested yet.

## Observation log

### 2026-12-17 — bench assembly
- Ben confirmed breadboard continuity and reported soldering and wiring the initial three boards.
- Last wiring photo was visually reviewed, with no obvious discrepancy reported. Final continuity/short-check outcomes not recorded.
- The LEDs had yet to be tested at this stage.

### E01 — First light result
- Ben confirmed that the wiring worked and the NeoPixel Jewel lit at about 12% brightness.
- All seven pixels glowed evenly in warm white. Ben observed no flicker or unusual warmth in any component.

### E03 — Warm-white breathing result
- Built for the XIAO ESP32-C3, then uploaded and verified the flash over USB.
- The serial monitor connected at 115200 baud after upload and showed no sketch output during the brief check. The sketch prints once at startup.
- Ben observed that the warm-white breathing was slow and subtle, and the lamp behaved as intended.
- USB current was not measured.

### E04 — Holiday pattern result
- Uploaded to the XIAO ESP32-C3 over USB. The flasher verified the write and reset the board.
- The serial monitor at 115200 baud reported `E04: Garland`, confirming that the running sketch advanced into the second scene.
- Visual check passed. Ben reported that the show looked great on the lamp.

### Next entry (fill in after experiment)
- Date / experiment:
- Firmware commit or version:
- Parameters:
- Actual behavior (including problems):
- Aesthetic impression:
- Next small experiment:
