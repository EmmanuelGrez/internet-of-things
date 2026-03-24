int ledPin = 12;

void setup() {
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");

  pinMode(ledPin, OUTPUT);
}

void loop() {
  digitalWrite(ledPin, HIGH);
  delay(10000);
}