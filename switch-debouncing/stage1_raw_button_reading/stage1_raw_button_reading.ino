/*
Stage 1 — Raw Button Reading

Reads the button signal directly using digitalRead() without any debounce.
Used to demonstrate the mechanical switch bouncing problem where
a single press may generate multiple detections.

Hardware:
Button -> D2
LED -> D13
*/

const int buttonPin = 2;
const int ledPin = 13;
int ledState = LOW;
boolean buttonState = LOW;

int pressed = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT);
}

void loop() {
  if (digitalRead(buttonPin) == HIGH && buttonState == LOW) {
    pressed++;
    buttonState = HIGH;
  } else if (digitalRead(buttonPin) == LOW && buttonState == HIGH) {
    buttonState = LOW;
  }

  if (pressed == 20) {
    digitalWrite(ledPin, HIGH);
  }
}