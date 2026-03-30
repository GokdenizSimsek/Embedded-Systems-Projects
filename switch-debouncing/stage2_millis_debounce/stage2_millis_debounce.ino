/*
Stage 2 — Software Debounce (millis)

Implements a non-blocking debounce algorithm using millis().
The button state must remain stable for 50 ms before it is
accepted as a valid press.

Hardware:
Button -> D2
LED -> D13
*/

const int buttonPin = 2;
const int ledPin = 13;

int pressed = 0;
bool stableState = HIGH;        // şu an kabul edilmiş (kararlı) durum
bool lastRaw = HIGH;            // en son okunan ham değer
unsigned long lastChange = 0;   // ham değer değiştiği an
const unsigned long debounceMs = 50;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  bool raw = digitalRead(buttonPin);

  // Ham okuma değiştiyse zaman damgası al
  if (raw != lastRaw) {
    lastChange = millis();
    lastRaw = raw;
  }

  // raw değer debounce süresi boyunca aynı kaldıysa kararlı say
  if ((millis() - lastChange) >= debounceMs) {
    // kararlı geçiş algılandı mı?
    if (stableState != raw) {
      stableState = raw;

      // HIGH -> LOW: butona gerçekten basıldı
      if (stableState == LOW) {
        pressed++;
        Serial.print("Count = ");
        Serial.println(pressed);

        if (pressed == 10) {
          digitalWrite(ledPin, HIGH);
          Serial.println("LED ON (exactly 10 presses)");
        }
      }
    }
  }
}