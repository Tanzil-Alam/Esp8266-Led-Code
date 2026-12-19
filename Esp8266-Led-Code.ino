const int ledPins[] = {D1, D2, D3, D5, D6, D7, D8};
const int numPins = sizeof(ledPins) / sizeof(ledPins[0]);

const unsigned long blinkIntervalMs = 200;

void setup() {
  for (int i = 0; i < numPins; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void loop() {
  for (int i = 0; i < numPins; i++) {
    digitalWrite(ledPins[i], HIGH);
    delay(blinkIntervalMs);
    digitalWrite(ledPins[i], LOW);
  }
}
