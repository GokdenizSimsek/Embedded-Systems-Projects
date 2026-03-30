/*
Stage 3 — Interrupt-Based Debounce

Uses an external interrupt (attachInterrupt) to detect button presses.
A debounce time window ensures that only one event is counted
per physical press.

Hardware:
Button -> D2
Blink LED -> D12
Result LED -> D13
*/

// ==== Pins ====
const byte buttonPin = 2;   // INT0 (D2)
const byte ledBlink  = 12;  // Example "other job": blinking LED
const byte ledResult = 13;  // LED will light up after 10 presses

// ==== Statuses shared with ISR ====
volatile unsigned int pressCount = 0;
volatile bool armed = true;                // is it ready to count each press
volatile unsigned long lastIsrTime = 0;    // last valid FALLING time

const unsigned long debounceMs   = 50;
const unsigned long blinkInterval = 300;   // blinking interval

unsigned long lastBlink = 0;
bool blinkState = LOW;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // D2 --- [Button] --- GND
  pinMode(ledBlink, OUTPUT);
  pinMode(ledResult, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(buttonPin), buttonISR, RISING); // trigger on press
  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();

  // 1) "Other function": Non-blocking blinking of the LED
  if (now - lastBlink >= blinkInterval) {
    lastBlink = now;
    blinkState = !blinkState;
    digitalWrite(ledBlink, blinkState);
  }

  // 2) gives the result in 10 presses
  noInterrupts();
  unsigned int c = pressCount;
  bool isArmed = armed;
  interrupts();

  if (c == 10) {
    digitalWrite(ledResult, HIGH);
  }

  // 3) RE-ARM: Was the button RELEASED? (pin back HIGH) and has the release jerk stopped?
  if (!isArmed && digitalRead(buttonPin) == HIGH && (now - lastIsrTime) >= debounceMs) {
    noInterrupts();
    armed = true;             // Reset for the next press
    interrupts();

    Serial.print("Button Pressed! Count = ");
    Serial.println(c);
  }
}

// ==== ISR: Count only the FIRST FALLING and lock ====
void buttonISR() {
  unsigned long now = millis();
  if (armed && (now - lastIsrTime) >= debounceMs) {
    pressCount++;
    armed = false;            // lock until released
    lastIsrTime = now;        // record the time of the press
  }
}
