// Arduino A - Sürekli 'A' gönderen basit PWM protokolü

const int DATA_PIN = 9;

// Bit zamanları (mikrosaniye)
const unsigned int BIT_ONE_HIGH_US   = 1500;  // 1 biti için HIGH süresi
const unsigned int BIT_ZERO_HIGH_US  = 500;   // 0 biti için HIGH süresi
const unsigned int BIT_LOW_GAP_US    = 500;   // her bitten sonra LOW süresi

void setup() {
  pinMode(DATA_PIN, OUTPUT);
  digitalWrite(DATA_PIN, LOW);

  Serial.begin(9600);
  while (!Serial) {}
  Serial.println("Sender ready. Type a character:");
}

void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\r' || c == '\n') {
      return; // line ending'leri atla
    }

    Serial.print("Sending: ");
    Serial.println(c);

    sendCharPWM(c);
  }
}

void sendBit(bool bit) {
  unsigned int highTime = bit ? BIT_ONE_HIGH_US : BIT_ZERO_HIGH_US;

  // HIGH fazı
  digitalWrite(DATA_PIN, HIGH);
  delayMicroseconds(highTime);

  // LOW fazı
  digitalWrite(DATA_PIN, LOW);
  delayMicroseconds(BIT_LOW_GAP_US);
}

void sendCharPWM(char c) {
  // 8 bit LSB-first
  for (int i = 0; i < 8; i++) {
    bool bit = (c >> i) & 0x01;
    sendBit(bit);
  }
}
