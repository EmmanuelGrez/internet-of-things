#define LED 14
#define BUTTON 32
bool estado;

void setup(){
  Serial.begin(115200);
  Serial.println("Hello, ESP32");

  pinMode(LED, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  estado = LOW;
}

void loop(){
  bool estadoButton = digitalRead(BUTTON);

  if(estadoButton == LOW){
    estado = !estado;
    digitalWrite(LED, estado);
    delay(400);
  }
}