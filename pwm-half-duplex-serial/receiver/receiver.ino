// Arduino B - PWM karakter alıcı (basit)

const int DATA_PIN = 9;

const unsigned long BIT_TIMEOUT_US = 200000; // 200 ms'e kadar bir biti bekle
const unsigned int  THRESHOLD_US   = 1000;   // 0/1 ayrım eşiği

void setup() {
  pinMode(DATA_PIN, INPUT);
  Serial.begin(9600);
  while (!Serial) { }
  Serial.println("Receiver ready.");
}

void loop() {
  char c;
  bool ok = receiveCharPWM(c);

  if (ok) {
    Serial.print("Received: ");
    Serial.println(c);
  } else {
    // Debug için istersen:
    // Serial.println("No char (timeout)");
  }
}

bool receiveCharPWM(char &outChar) {
  byte value = 0;
  bool ok;

  // İlk biti bekle: herhangi bir HIGH darbesi gördüğümüzde başlıyoruz
  unsigned long firstPulse = pulseIn(DATA_PIN, HIGH, BIT_TIMEOUT_US);
  if (firstPulse == 0) {
    return false;  // hiç HIGH gelmedi
  }

  // Bu darbe ilk bit kabul edilebilir, onu da sınıflandıralım:
  bool firstBit = classifyBit(firstPulse);
  value |= (firstBit ? 1 : 0) << 0;

  // Kalan 7 bit için:
  for (int i = 1; i < 8; i++) {
    unsigned long highTime = pulseIn(DATA_PIN, HIGH, BIT_TIMEOUT_US);
    if (highTime == 0) {
      return false;  // zaman aşımı → karakter bozuldu
    }

    bool bit = classifyBit(highTime);
    value |= (bit ? 1 : 0) << i;
  }

  outChar = (char)value;
  return true;
}

bool classifyBit(unsigned long highTime) {
  // Debug için:
  // Serial.print("highTime = ");
  // Serial.println(highTime);

  // Senin ölçtüğün değerler:
  // 0 biti ~ 497–509 µs civarı → THRESHOLD 1000 mantıklı
  return (highTime > THRESHOLD_US);  // büyükse 1, küçükse 0
}
