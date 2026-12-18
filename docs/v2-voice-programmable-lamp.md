# V2 concept — A lamp you can reprogram by talking to it

Shelve this idea until the first lamp is finished. V2 could have more LEDs, a microphone, and more sensors to give it a wider range of light patterns and ways to respond to the room.

## What it would feel like

> Hey Seed, make a cool spiral pattern now.

The lamp listens for a wake phrase such as “Hey Seed” or “Hey Lamp.” Once it hears the phrase, it captures the request and sends it to a cloud language model. The model generates or edits the code for the behavior, and the resulting update goes straight back to the lamp. The person asking sees the new pattern on the physical lamp without plugging it into a computer or uploading a sketch by hand.

The same conversation could change how the lamp responds to sensors. “When I walk closer, make the spiral tighten and the light get warmer.” A follow-up like “Keep that, but let it settle more slowly when I walk away” would revise the current behavior in plain English.

## The part that stays in place

Give the lamp a stable core for wake-word detection, request handling, and installing updates. A voice request should only change the lighting and sensor behavior, so the lamp can still hear the next request or restore the last working behavior if an update fails.

The upload mechanism is open. One possibility is a small behavior program that runs inside the core with a defined interface for the lamp's LEDs and sensors. Another is over-the-air delivery of a compiled behavior component, with the core and a working fallback kept separate from the part being replaced.

## Questions for later

- What LED layout would make a spiral read clearly, and which sensors would give the lamp interesting things to respond to?
- How should the lamp signal that it heard the wake phrase, is working on a change, or has applied it?
- Can wake-word detection stay local, with only the request after the wake phrase sent to the cloud?
- Should a spoken “undo” restore just the last behavior, or should the lamp remember a few versions it can return to by name?
