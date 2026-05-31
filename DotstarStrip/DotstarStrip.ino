/*
  DotstarStrip

  Placeholder Arduino sketch.
  Replace this with the real project behavior once the description,
  board, pins, and hardware dependencies are known.
*/

const unsigned long HEARTBEAT_INTERVAL_MS = 1000;
const int STATUS_LED_PIN = LED_BUILTIN;

unsigned long lastHeartbeatMs = 0;
bool statusLedOn = false;

void setup() {
  pinMode(STATUS_LED_PIN, OUTPUT);
}

void loop() {
  const unsigned long nowMs = millis();

  if (nowMs - lastHeartbeatMs >= HEARTBEAT_INTERVAL_MS) {
    lastHeartbeatMs = nowMs;
    statusLedOn = !statusLedOn;
    digitalWrite(STATUS_LED_PIN, statusLedOn ? HIGH : LOW);
  }
}
