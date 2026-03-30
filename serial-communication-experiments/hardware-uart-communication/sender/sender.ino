static int n = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.println("Hello from Arduino1: " + String(n));
  n++;
  delay(1000);
}