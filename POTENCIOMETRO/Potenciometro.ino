#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "";
const char* password = "AULA23_FPOO";

WebServer server(80);

const int potPin = 34;

const char* htmlPage = R"rawliteral(
<!doctype html>
<html>
<head>
  <meta charset="UTF-8">
  <title>Potenciometro</title>
</head>
<body>
  <h1>Lectura del potenciometro</h1>
  <p id="potValue">---</p>

  <script>
    function updatePot() {
      fetch("/pot")
        .then(response => response.text())
        .then(data => {
          document.getElementById("potValue").innerText = data;
        });
    }

    setInterval(updatePot, 1000);
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void handlePot() {
  int value = analogRead(potPin);
  server.send(200, "text/plain", String(value));
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/pot", handlePot);
  server.begin();
}

void loop() {
  server.handleClient();
}