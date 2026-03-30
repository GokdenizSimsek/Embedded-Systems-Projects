#include <SoftwareSerial.h>
SoftwareSerial soft(4, 5); // RX=4, TX=5

const long BAUD = 115200; // 2400/4800/9600/19200/57600/115200

unsigned long total_msgs = 0;
unsigned long error_msgs = 0;
unsigned long last_report = 0;

uint8_t checksum16(uint16_t v) {
  uint8_t hi = (v >> 8) & 0xFF;
  uint8_t lo = v & 0xFF;
  return (hi ^ lo);
}

void setup() {
  Serial.begin(9600);
  soft.begin(BAUD);
  Serial.println("SoftSerial is receiver ready.");
}

bool parsePacket(const String& line, unsigned long &numOut, uint8_t &csOut) {
  // "N:<number>,C:<cs>" waiting
  int nPos = line.indexOf("N:");
  int cPos = line.indexOf(",C:");
  if (nPos < 0 || cPos < 0) return false;

  String nStr = line.substring(nPos + 2, cPos);
  String cStr = line.substring(cPos + 3);
  nStr.trim(); cStr.trim();

  if (nStr.length() == 0 || cStr.length() == 0) return false;

  numOut = nStr.toInt();
  csOut = (uint8_t)cStr.toInt();
  return true;
}

void loop() {
  if (soft.available()) {
    String line = soft.readStringUntil('\n');
    line.trim();
    if (line.length() == 0) return;

    unsigned long n;
    uint8_t cs;
    bool ok = parsePacket(line, n, cs);
    if (ok) {
      uint8_t expect = checksum16((uint16_t)n);
      if (expect != cs) error_msgs++;
      total_msgs++;
    } else {
      // error
      error_msgs++;
      total_msgs++;
    }
  }

  // Each second report
  if (millis() - last_report > 1000) {
    last_report = millis();
    float errRate = (total_msgs == 0) ? 0.0 : (100.0f * error_msgs / (float)total_msgs);
    Serial.print("Sum: "); Serial.print(total_msgs);
    Serial.print(" | Error: "); Serial.print(error_msgs);
    Serial.print(" | Error%: "); Serial.println(errRate, 2);
  }
}
