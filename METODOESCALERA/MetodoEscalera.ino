const int ledPin = 14;
const int botonEncender = 32;
const int botonApagar = 33;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(botonEncender, INPUT_PULLUP);
  pinMode(botonApagar, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.println("Hola ESP32"); // 👈 mensaje al iniciar
}

void loop() {
  // Leer botones
  bool estadoEncender = digitalRead(botonEncender);
  bool estadoApagar = digitalRead(botonApagar);

  // Botón para ENCENDER
  if (estadoEncender == LOW) {
    digitalWrite(ledPin, HIGH);
    Serial.println("LED ENCENDIDO");
    delay(200);
  }

  // Botón para APAGAR
  if (estadoApagar == LOW) {
    digitalWrite(ledPin, LOW);
    Serial.println("LED APAGADO");
    delay(200);
  }
}