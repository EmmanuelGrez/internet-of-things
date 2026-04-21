#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <ArduinoJson.h>

// 🔹 WiFi
const char* ssid = "ALUMNOS TEC";
const char* password = "";

WebServer server(80);

float temperatura = 0;


void obtenerClima() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = "https://api.open-meteo.com/v1/forecast?latitude=25.67&longitude=-100.31&current_weather=true";
    
    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      String payload = http.getString();
     
      DynamicJsonDocument doc(1024);
      deserializeJson(doc, payload);

      temperatura = doc["current_weather"]["temperature"];
    }

    http.end();
  }
}

// 📡 Endpoint que devuelve temperatura en JSON
void handleTemp() {
  obtenerClima();
  String json = "{\"temp\":" + String(temperatura) + "}";
  server.send(200, "application/json", json);
}

// 🌐 Página web bonita
void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Clima ESP32</title>
    <style>
      body {
        font-family: Arial;
        text-align: center;
        background: linear-gradient(to right, #4facfe, #00f2fe);
        color: white;
      }
      .card {
        margin-top: 50px;
        padding: 20px;
        border-radius: 15px;
        background: rgba(0,0,0,0.3);
        display: inline-block;
      }
      h1 { font-size: 2.5em; }
      h2 { font-size: 3em; }
    </style>
  </head>
  <body>
    <div class="card">
      <h1>🌡️ Temperatura actual</h1>
      <h2 id="temp">-- °C</h2>
    </div>

    <script>
      function actualizar() {
        fetch("/temp")
        .then(res => res.json())
        .then(data => {
          document.getElementById("temp").innerText = data.temp + " °C";
        });
      }

      setInterval(actualizar, 3000);
      actualizar();
    </script>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Conectando");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/temp", handleTemp);

  server.begin();
}

void loop() {
  server.handleClient();
}