#include <SoftwareSerial.h>
SoftwareSerial soft(2, 3); // RX, TX

const long BAUD = 115200; // 2400/4800/9600/19200/57600/115200
unsigned long counter = 0;

uint8_t checksum16(uint16_t v) {
  uint8_t hi = (v >> 8) & 0xFF;
  uint8_t lo = v & 0xFF;
  return (hi ^ lo); // XOR
}

void setup() {
  soft.begin(BAUD);
}

void loop() {
  uint8_t cs = checksum16(counter);
  // Package format: N:<number>,C:<checksum>\n
  soft.print("N:");
  soft.print(counter);
  soft.print(",C:");
  soft.print(cs);
  soft.print('\n');

  counter++;
  delay(5);
}