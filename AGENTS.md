# Repository Notes

This workspace contains a simple Arduino project scaffold.

## Current State

- The Arduino sketch is in `DotstarStrip/DotstarStrip.ino`.
- The target board is Arduino UNO.
- The LED hardware is a 150 LED Adafruit DotStar / APA102 strip.
- The sketch uses the Adafruit DotStar library and hardware SPI.
- Wiring is Arduino D11/MOSI for DATA and D13/SCK for CLOCK.

## Guidance For Future Work

- Keep new files scoped to the requested project or feature.
- Update `README.md` when the project description is known.
- If Arduino CLI or a board target is introduced, document the exact compile/upload commands here.
- Keep hardware pin choices named as constants near the top of the sketch.
- Do not add large frame buffers unless SRAM usage is checked for Arduino UNO.
