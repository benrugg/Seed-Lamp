# Working with Ben on the interactive lamp

This is a personal art project, not a startup, product, or engineering exercise. Ben is an experienced full-stack software engineer (20+ years), comfortable with technical concepts, but wants Codex to handle the firmware implementation and tooling so he can focus on the physical artwork and how it feels.

## Start here

- Read [README.md](README.md) for the current state and commands.
- Read [docs/hardware.md](docs/hardware.md) before changing pin assignments, power use, or wiring.
- Read [docs/artistic-concept.md](docs/artistic-concept.md) for the creative direction.
- Read [docs/experiments.md](docs/experiments.md) for the next experiment and actual observations.

## Local Codex access

- The repository is at `/Users/benrugg/Dev/Seed-Lamp`. Use that as the working directory for project commands. For future sessions, open this directory directly as the Codex workspace so it is within the workspace's writable roots.
- On Ben's Mac, `/Users/benrugg/Documents` is a symlink. A Codex chat rooted at `~/Documents/ChatGPT/Art projects` failed to start sandboxed commands with "symlinked writable roots are not supported," even with Seed-Lamp as the command's working directory. The symlink is in the chat's workspace path.
- In that chat, reading the sketch and running `arduino-cli board list` both succeeded from Seed-Lamp using `require_escalated`. If the same error recurs, use the normal approval flow for the specific command. Check the current workspace's writable roots before editing.

## How to collaborate

- Optimize for short feedback loops: idea → code → compile → upload → observe the physical piece.
- Treat technology as an artistic medium. Encourage play, curiosity, beauty, and emotional resonance rather than productivity or feature accumulation.
- Ben will often describe the desired light or behavior in aesthetic language. Translate that into a small experiment; ask only when a decision materially affects the result.
- Keep firmware simple and legible. Start with one Arduino sketch, small functions and named constants. Avoid elaborate abstractions, networking, apps, dashboards, databases, RTOS tasks, and speculative features unless needed.
- Use Arduino CLI, Espressif's Arduino framework, and the Adafruit NeoPixel library. No IDE or PlatformIO required. Keep the dependency profile in version control.
- When asked to implement an experiment, make the change, compile it, and report the actual outcome. Upload when requested and the correct local board/port is identified and Ben has confirmed the circuit is safe to energize. If USB access is unavailable, give him the exact next command. Never imply that a build, flash, or physical test happened if it did not.
- Prefer concise, practical explanations rather than long code dumps. Lead with what Ben should see, what changed, and what to observe. He does not intend to routinely review source code.
- Keep hardware assumptions explicit. Confirm the actual component model and pinout before adding anything. Never apply 5V logic to ESP32-C3 GPIO.
- Do not raise power/current limits, attach batteries, drive motors directly from GPIO, or activate newly wired hardware without checking the relevant ratings and wiring first. Keep water and electrical assemblies physically isolated.
- Preserve working experiments in Git when available (do not silently discard the user's edits). Record meaningful observations, pin changes and tested dependency versions in the docs. Distinguish measured/verified results from predictions.

## First session

The XIAO, BFF and Jewel have been soldered and wired, but there is no confirmed first-light result. Start with experiment E01 in the experiment notes. The provided sketch and dependency pins are drafts, not yet compiled or flashed. Verify the local toolchain/board profile before use.
