#include <Arduino.h>

const uint8_t PIN_BTN = 2;

volatile bool tick1s = false;
volatile uint8_t ss = 0, mm = 0, hh = 0;
volatile bool btnFlag   = false;
volatile bool btnLocked = false;
volatile uint32_t btnCount = 0;
uint32_t lastPrintMs = 0;
const uint32_t PRINT_PERIOD_MS = 100;
uint16_t wave = 0;
int16_t waveStep = 20;

void setupTimer1_1Hz() {
  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCCR1B |= (1 << WGM12);   // CTC mode
  OCR1A = 15624;            // 1 Hz @ 16MHz, prescaler 1024
  TIMSK1 |= (1 << OCIE1A);  // enable compare A interrupt
  TCCR1B |= (1 << CS12) | (1 << CS10); // prescaler 1024
  sei();
}
ISR(TIMER1_COMPA_vect) {
  tick1s = true;
}
void onButtonISR() {
  if (!btnLocked) {
    btnLocked = true;
    btnFlag   = true;
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BTN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_BTN), onButtonISR, FALLING);
  setupTimer1_1Hz();

  Serial.println("Exp3 ready. Open Serial Plotter to view wave and press data.");
}

void loop() {
  if (tick1s) {
    tick1s = false;
    ss++;
    if (ss >= 60) { ss = 0; mm++; }
    if (mm >= 60) { mm = 0; hh++; }
    if (hh >= 24) { hh = 0; }

    char buf[16];
    snprintf(buf, sizeof(buf), "%02u:%02u:%02u", hh, mm, ss);
    Serial.print("[RTC] ");
    Serial.println(buf);
  }

  if (btnFlag) {
    btnFlag = false;
    btnCount++;
    Serial.print("[INT] Button pressed. Total=");
    Serial.println(btnCount);
  }

  if (btnLocked && digitalRead(PIN_BTN) == HIGH) {
    btnLocked = false;
  }

  uint32_t nowMs = millis();
  if (nowMs - lastPrintMs >= PRINT_PERIOD_MS) {
    lastPrintMs = nowMs;

    int32_t next = (int32_t)wave + waveStep;
    if (next > 300) {
      next = 300;
      waveStep = -waveStep;
    } else if (next < 0) {
      next = 0;
      waveStep = -waveStep;
    }
    wave = (uint16_t)next;

    Serial.print("wave:");
    Serial.print(wave);
    Serial.print(" press:");
    Serial.println(btnCount);
  }
}