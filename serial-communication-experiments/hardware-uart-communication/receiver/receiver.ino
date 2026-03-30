void setup() {
  Serial.begin(9600);
  Serial.println("Receiver ready...");
}

void loop() {
  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');
    Serial.print("Received: ");
    Serial.println(msg);
  }
}