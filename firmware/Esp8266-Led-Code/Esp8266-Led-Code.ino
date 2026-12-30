const int ledPins[] = {D2, D3, D5, D6, D7, D8};
const int numPins = sizeof(ledPins) / sizeof(ledPins[0]);

const unsigned long blinkIntervalMs = 100;
const unsigned long allBlinkIntervalMs = 250;
const unsigned long switchIntervalMs = 2500;

int mode = 0;
int indexPos = 0;
int direction = 1;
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
    mode = (mode + 1) % 5;
    indexPos = 0;
    direction = 1;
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
  } else if (mode == 1) {
    if (now - lastStep >= allBlinkIntervalMs) {
      lastStep = now;
      ledState = !ledState;
      for (int i = 0; i < numPins; i++) {
        digitalWrite(ledPins[i], ledState ? HIGH : LOW);
      }
    }
  } else if (mode == 2) {
    if (now - lastStep >= blinkIntervalMs) {
      lastStep = now;
      digitalWrite(ledPins[indexPos], LOW);
      indexPos += direction;
      if (indexPos == numPins - 1 || indexPos == 0) {
        direction = -direction;
      }
      digitalWrite(ledPins[indexPos], HIGH);
    }
  } else if (mode == 3) {
    if (now - lastStep >= blinkIntervalMs) {
      lastStep = now;
      ledState = !ledState;
      for (int i = 0; i < numPins; i++) {
        bool turnOn = (i % 2 == 0) ? ledState : !ledState;
        digitalWrite(ledPins[i], turnOn ? HIGH : LOW);
      }
    }
  } else {
    if (now - lastStep >= blinkIntervalMs) {
      lastStep = now;
      if (indexPos < numPins) {
        digitalWrite(ledPins[indexPos], HIGH);
        indexPos++;
      } else {
        for (int i = 0; i < numPins; i++) {
          digitalWrite(ledPins[i], LOW);
        }
        indexPos = 0;
      }
    }
  }
}
