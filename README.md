# DotstarStrip

An Arduino UNO light show for a 150 LED Adafruit DotStar / APA102 strip using the hardware SPI bus. The sketch runs eight active procedural patterns, holds each one for one minute, then loops back to the first pattern continuously.

## Structure

- `DotstarStrip/DotstarStrip.ino` - main Arduino sketch
- `AGENTS.md` - workspace notes for future automation

## Requirements

- Arduino UNO
- 150 LED Adafruit DotStar / APA102 strip
- External regulated 5V power supply sized for the strip
- Arduino IDE
- Adafruit DotStar library

Install the library from Arduino IDE:

1. Open Library Manager.
2. Search for `Adafruit DotStar`.
3. Install `Adafruit DotStar` and any dependency Arduino IDE requests.

## Wiring

```text
DotStar CI / CLOCK  -> Arduino D13 / SCK
DotStar DI / DATA   -> Arduino D11 / MOSI
DotStar 5V          -> External regulated 5V supply +
DotStar GND         -> External supply - AND Arduino GND
```

The sketch also prints this wiring diagram to the Serial Monitor at `115200` baud on startup.

Important power notes:

- Do not power 150 LEDs from the Arduino 5V pin.
- 150 RGB LEDs can draw up to about 9A at full white.
- Tie the LED power supply ground and Arduino ground together.
- Recommended: 300-500 ohm resistor on the data line and a large capacitor across LED 5V/GND near the strip.

## Getting Started

1. Wire the strip as shown above.
2. Open `DotstarStrip/DotstarStrip.ino` in the Arduino IDE.
3. Select `Arduino Uno`.
4. Select the correct serial port.
5. Upload.

## Patterns

Each pattern runs for one minute:

- Rainbow orbit
- Comet storm
- Lava lamp
- Scanner clash
- Sparkle nebula
- Aurora ribbon
- Meteor pulse
- Color engine

The sketch uses the Arduino UNO hardware SPI pins, so `DATA_PIN` and `CLOCK_PIN` are documented constants rather than software SPI constructor arguments.
