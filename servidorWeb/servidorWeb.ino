#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "INFINITUM9FE0";
const char* password = "F3yFF7kD37";

WebServer server(80);
const int ledPin = 14;

void handleRoot() {
  server.send(200, "text/html",
  "<h1>Controlar Led</h1>"
  "<p><a href=\"/on\"><button>ON</button></a></p>"
  "<p><a href=\"/off\"><button>OFF</button></a></p>");
}

void handleOn() {
  digitalWrite(ledPin, HIGH);
  server.send(200, "text/html", "LED ENCENDIDO <br><a href=\"/\">Volver</a>");
}

void handleOff() {
  digitalWrite(ledPin, LOW);
  server.send(200, "text/html", "LED APAGADO <br><a href=\"/\">Volver</a>");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.println("Conectando a WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

void loop() {
  server.handleClient();
}