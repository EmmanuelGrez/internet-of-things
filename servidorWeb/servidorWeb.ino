#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "23_F";
const char* password = "";

WebServer server(80);

const int ledPin = 14;

void handleRoot() {
  String html = "<h1>Controlar Led</h1>";
  html += "<p><a href=\"/on\"><button>ON</button></a></p>";
  html += "<p><a href=\"/off\"><button>OFF</button></a></p>";
  server.send(200, "text/html", html);
}

void handleOn() {
  digitalWrite(ledPin, HIGH);
  server.send(200, "text/html",
              "LED ENCENDIDO <br><a href=\"/\">Volver</a>");
}

void handleOff() {
  digitalWrite(ledPin, LOW);
  server.send(200, "text/html",
              "LED APAGADO <br><a href=\"/\">Volver</a>");
}

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.begin(115200);
  delay(400);

  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  serial.println("IP del servidor :")
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

void loop() {
  server.handleClient();
}