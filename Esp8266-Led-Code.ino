const int ledPins[] = {D1, D2, D3, D5, D6, D7, D8};
const int numPins = sizeof(ledPins) / sizeof(ledPins[0]);

const unsigned long blinkIntervalMs = 200;
const unsigned long allBlinkIntervalMs = 500;
const unsigned long switchIntervalMs = 2000;

int mode = 0;
int indexPos = 0;
bool ledState = false;
unsigned long lastModeSwitch = 0;
unsigned long lastStep = 0;

void setup() {
  for (int i = 0; i < numPins; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
}

void loop() {
  unsigned long now = millis();

  if (now - lastModeSwitch >= switchIntervalMs) {
    lastModeSwitch = now;
    mode = (mode + 1) % 2;
    indexPos = 0;
    lastStep = now;
    ledState = false;
    for (int i = 0; i < numPins; i++) {
      digitalWrite(ledPins[i], LOW);
    }
  }

  if (mode == 0) {
    if (now - lastStep >= blinkIntervalMs) {
      lastStep = now;
      digitalWrite(ledPins[indexPos], LOW);
      indexPos = (indexPos + 1) % numPins;
      digitalWrite(ledPins[indexPos], HIGH);
    }
  } else {
    if (now - lastStep >= allBlinkIntervalMs) {
      lastStep = now;
      ledState = !ledState;
      for (int i = 0; i < numPins; i++) {
        digitalWrite(ledPins[i], ledState ? HIGH : LOW);
      }
    }
  }
}
