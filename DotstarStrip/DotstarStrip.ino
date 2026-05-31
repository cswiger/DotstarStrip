/*
  DotstarStrip

  Arduino UNO light show for 150 Adafruit DotStar / APA102 LEDs.

  Wiring for UNO hardware SPI:
    DotStar CI / CLOCK -> Arduino D13 / SCK
    DotStar DI / DATA  -> Arduino D11 / MOSI
    DotStar 5V         -> External 5V LED power supply +
    DotStar GND        -> External power supply - and Arduino GND

  Install the "Adafruit DotStar" library in the Arduino IDE.
*/

#include <Adafruit_DotStar.h>
#include <SPI.h>

const uint16_t LED_COUNT = 150;
const uint8_t DATA_PIN = 11;
const uint8_t CLOCK_PIN = 13;
const uint8_t BRIGHTNESS = 72;
const unsigned long PATTERN_TIME_MS = 60000UL;
const unsigned long FRAME_TIME_MS = 24;

// Hardware SPI uses UNO D11/MOSI for data and D13/SCK for clock.
// Most Adafruit DotStar strips use BRG color order. If red/green/blue
// appear swapped, try DOTSTAR_BGR or DOTSTAR_RGB here.
Adafruit_DotStar strip(LED_COUNT, DOTSTAR_BRG);

typedef void (*PatternFn)(uint32_t elapsedMs, uint16_t frame);

void rainbowOrbit(uint32_t elapsedMs, uint16_t frame);
void cometStorm(uint32_t elapsedMs, uint16_t frame);
void lavaLamp(uint32_t elapsedMs, uint16_t frame);
void scannerClash(uint32_t elapsedMs, uint16_t frame);
void sparkleNebula(uint32_t elapsedMs, uint16_t frame);
void auroraRibbon(uint32_t elapsedMs, uint16_t frame);
void meteorPulse(uint32_t elapsedMs, uint16_t frame);
void colorEngine(uint32_t elapsedMs, uint16_t frame);

const PatternFn PATTERNS[] = {
  rainbowOrbit,
  cometStorm,
  lavaLamp,
  scannerClash,
  sparkleNebula,
  auroraRibbon,
  meteorPulse,
  colorEngine
};

const uint8_t PATTERN_COUNT = sizeof(PATTERNS) / sizeof(PATTERNS[0]);

uint8_t currentPattern = 0;
uint16_t frameCounter = 0;
unsigned long patternStartedMs = 0;
unsigned long lastFrameMs = 0;

uint8_t wave8(uint16_t angle) {
  angle &= 255;
  if (angle < 128) {
    return angle << 1;
  }
  return (255 - angle) << 1;
}

uint8_t softWave8(uint16_t angle) {
  const uint8_t x = wave8(angle);
  return (uint16_t)x * x / 255;
}

uint8_t scale8(uint8_t value, uint8_t amount) {
  return ((uint16_t)value * amount) >> 8;
}

uint32_t color(uint8_t r, uint8_t g, uint8_t b) {
  return strip.Color(r, g, b);
}

uint32_t wheel(uint8_t position) {
  position = 255 - position;
  if (position < 85) {
    return color(255 - position * 3, 0, position * 3);
  }
  if (position < 170) {
    position -= 85;
    return color(0, position * 3, 255 - position * 3);
  }
  position -= 170;
  return color(position * 3, 255 - position * 3, 0);
}

uint32_t dimColor(uint32_t c, uint8_t amount) {
  const uint8_t r = scale8((uint8_t)(c >> 16), amount);
  const uint8_t g = scale8((uint8_t)(c >> 8), amount);
  const uint8_t b = scale8((uint8_t)c, amount);
  return color(r, g, b);
}

uint32_t mixColor(uint32_t a, uint32_t b, uint8_t amountB) {
  const uint8_t amountA = 255 - amountB;
  const uint8_t r = scale8((uint8_t)(a >> 16), amountA) + scale8((uint8_t)(b >> 16), amountB);
  const uint8_t g = scale8((uint8_t)(a >> 8), amountA) + scale8((uint8_t)(b >> 8), amountB);
  const uint8_t bl = scale8((uint8_t)a, amountA) + scale8((uint8_t)b, amountB);
  return color(r, g, bl);
}

void clearStrip() {
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, 0);
  }
}

void addSparkles(uint8_t count, uint8_t hueBase, uint8_t chance) {
  for (uint8_t s = 0; s < count; s++) {
    if (random(255) < chance) {
      const uint16_t p = random(LED_COUNT);
      strip.setPixelColor(p, wheel(hueBase + random(96)));
    }
  }
}

void printWiringDiagram() {
  Serial.println();
  Serial.println(F("DotstarStrip wiring for Arduino UNO hardware SPI"));
  Serial.println(F("-------------------------------------------------"));
  Serial.println(F("DotStar CI / CLOCK  -> Arduino D13 / SCK"));
  Serial.println(F("DotStar DI / DATA   -> Arduino D11 / MOSI"));
  Serial.println(F("DotStar 5V          -> External regulated 5V supply +"));
  Serial.println(F("DotStar GND         -> External supply - AND Arduino GND"));
  Serial.println(F("Use a supply sized for the strip; 150 LEDs can draw up to about 9A at full white."));
  Serial.println(F("Optional: 300-500 ohm resistor on DATA, large capacitor across LED 5V/GND."));
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  printWiringDiagram();

  randomSeed(analogRead(A0) ^ micros());

  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  clearStrip();
  strip.show();

  patternStartedMs = millis();
  lastFrameMs = patternStartedMs;
}

void loop() {
  const unsigned long now = millis();

  if (now - patternStartedMs >= PATTERN_TIME_MS) {
    currentPattern = (currentPattern + 1) % PATTERN_COUNT;
    patternStartedMs = now;
    frameCounter = 0;
    clearStrip();
    Serial.print(F("Pattern "));
    Serial.print(currentPattern + 1);
    Serial.print(F(" / "));
    Serial.println(PATTERN_COUNT);
  }

  if (now - lastFrameMs >= FRAME_TIME_MS) {
    lastFrameMs = now;
    PATTERNS[currentPattern](now - patternStartedMs, frameCounter++);
    strip.show();
  }
}

void rainbowOrbit(uint32_t elapsedMs, uint16_t frame) {
  const uint8_t drift = elapsedMs >> 4;
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    const uint8_t orbit = (i * 256UL / LED_COUNT) + drift;
    const uint8_t shimmer = 132 + (softWave8(i * 9 + frame * 3) >> 1);
    strip.setPixelColor(i, dimColor(wheel(orbit), shimmer));
  }
}

void cometStorm(uint32_t elapsedMs, uint16_t frame) {
  clearStrip();
  const int16_t cometA = (elapsedMs / 18) % (LED_COUNT + 24) - 12;
  const int16_t cometB = LED_COUNT - 1 - ((elapsedMs / 25) % (LED_COUNT + 30) - 15);
  const int16_t cometC = (elapsedMs / 11) % (LED_COUNT + 40) - 20;

  for (uint16_t i = 0; i < LED_COUNT; i++) {
    uint8_t glow = 0;
    const int16_t da = abs((int16_t)i - cometA);
    const int16_t db = abs((int16_t)i - cometB);
    const int16_t dc = abs((int16_t)i - cometC);
    if (da < 18) glow = max(glow, (uint8_t)(255 - da * 14));
    if (db < 24) glow = max(glow, (uint8_t)(220 - db * 9));
    if (dc < 9) glow = max(glow, (uint8_t)(255 - dc * 28));

    const uint32_t cyan = color(0, 210, 255);
    const uint32_t magenta = color(255, 0, 190);
    strip.setPixelColor(i, dimColor(mixColor(cyan, magenta, wave8(i * 5 + frame * 4)), glow));
  }

  addSparkles(5, frame * 2, 70);
}

void lavaLamp(uint32_t elapsedMs, uint16_t frame) {
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    const uint8_t heatA = softWave8(i * 5 + frame * 2);
    const uint8_t heatB = softWave8(180 - i * 3 + frame);
    const uint8_t heat = min(255, heatA + heatB / 2);

    uint8_t r = 90 + scale8(heat, 165);
    uint8_t g = scale8(heat, wave8(i * 2 + elapsedMs / 37));
    uint8_t b = scale8(softWave8(i * 7 - frame * 3), 50);
    strip.setPixelColor(i, color(r, g, b));
  }
}

void scannerClash(uint32_t elapsedMs, uint16_t frame) {
  const uint8_t baseHue = frame;
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, dimColor(wheel(baseHue + i * 2), 18));
  }

  const uint16_t sweep = (elapsedMs / 9) % ((LED_COUNT - 1) * 2);
  const int16_t eye = sweep < LED_COUNT ? sweep : (LED_COUNT - 1) * 2 - sweep;
  const uint16_t sweep2 = (elapsedMs / 13 + LED_COUNT / 2) % ((LED_COUNT - 1) * 2);
  const int16_t eye2 = sweep2 < LED_COUNT ? sweep2 : (LED_COUNT - 1) * 2 - sweep2;

  for (uint16_t i = 0; i < LED_COUNT; i++) {
    const int16_t d1 = abs((int16_t)i - eye);
    const int16_t d2 = abs((int16_t)i - eye2);
    if (d1 < 12) strip.setPixelColor(i, dimColor(color(255, 32, 0), 255 - d1 * 20));
    if (d2 < 16) strip.setPixelColor(i, dimColor(color(0, 80, 255), 255 - d2 * 14));
  }
}

void sparkleNebula(uint32_t elapsedMs, uint16_t frame) {
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    const uint8_t cloud = softWave8(i * 4 + frame) / 2 + softWave8(i * 11 - frame * 2) / 3;
    const uint32_t violet = color(75, 0, 180);
    const uint32_t teal = color(0, 210, 160);
    strip.setPixelColor(i, dimColor(mixColor(violet, teal, wave8(i * 3 + elapsedMs / 21)), 28 + cloud));
  }
  addSparkles(18, 120 + frame, 190);
}

void auroraRibbon(uint32_t elapsedMs, uint16_t frame) {
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    const uint8_t curtain = softWave8(i * 3 + frame * 2);
    const uint8_t fold = wave8(i * 8 - elapsedMs / 12);
    const uint8_t green = 40 + scale8(curtain, 190);
    const uint8_t blue = 35 + scale8(fold, 180);
    const uint8_t red = scale8(softWave8(i * 2 + frame), 70);
    strip.setPixelColor(i, color(red, green, blue));
  }
}

void meteorPulse(uint32_t elapsedMs, uint16_t frame) {
  clearStrip();
  const uint16_t center = (elapsedMs / 16) % LED_COUNT;
  const uint8_t pulse = softWave8(frame * 5);

  for (uint16_t i = 0; i < LED_COUNT; i++) {
    const uint16_t forward = (i + LED_COUNT - center) % LED_COUNT;
    const uint16_t backward = (center + LED_COUNT - i) % LED_COUNT;
    const uint16_t distance = min(forward, backward);

    if (distance < 34) {
      const uint8_t level = 255 - distance * 7;
      const uint32_t hot = color(255, 210, 80);
      const uint32_t cool = color(20, 40, 255);
      strip.setPixelColor(i, dimColor(mixColor(cool, hot, pulse), level));
    }
  }

  for (uint8_t p = 0; p < 3; p++) {
    const uint16_t pos = (center + p * 47 + frame) % LED_COUNT;
    strip.setPixelColor(pos, color(255, 255, 255));
  }
}

void colorEngine(uint32_t elapsedMs, uint16_t frame) {
  const uint8_t throttle = softWave8(frame * 4);
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    const uint8_t piston = softWave8(i * 17 + frame * 6);
    const uint8_t hue = i * 5 + elapsedMs / 18;
    const uint8_t amount = 35 + scale8(max(piston, throttle), 220);
    strip.setPixelColor(i, dimColor(wheel(hue), amount));
  }

  if ((frame & 7) == 0) {
    for (uint8_t i = 0; i < 6; i++) {
      strip.setPixelColor(random(LED_COUNT), color(255, 255, 255));
    }
  }
}
