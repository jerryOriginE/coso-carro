#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

auto& wifi = WiFi;

const char* AP_SSID = "ESP32-Carro";
const char* AP_PASSWORD = "test1234";

WebServer server(80);
DNSServer dnsServer;

const byte DNS_PORT = 53;

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>ESP32 Control</title>

    <style>
        body {
            font-family: Arial, sans-serif;
            text-align: center;
            background: #222;
            color: white;
            padding-top: 50px;
        }

        button {
            font-size: 24px;
            padding: 15px 30px;
            border: none;
            border-radius: 10px;
            background: #007bff;
            color: white;
            cursor: pointer;
        }

        button:active {
            background: #0056b3;
        }
    </style>
</head>

<body>
    <h1>Hello from ESP32!</h1>

    <p>ESP32 web server is running.</p>

    <button onclick="sendCommand()">
        Press Me
    </button>

    <p id="status"></p>

    <script>
        function sendCommand() {
            fetch("/button")
                .then(response => response.text())
                .then(data => {
                    document.getElementById("status").innerText = data;
                })
                .catch(error => {
                    document.getElementById("status").innerText = "Error";
                });
        }
    </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleButton() {
  Serial.println("BUTTON PRESSED");
  server.send(302, "test/plain", "");
}

void handleNotFound() {
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

void setup() {
  Serial.begin(115200);

  wifi.mode(WIFI_AP);
  wifi.softAP(AP_SSID, AP_PASSWORD);

  Serial.println();
  Serial.println("ESP32 Access Point Init");
  Serial.println("SSID: ");
  Serial.println("AP_SSID");

  Serial.println("Password: ");
  Serial.println("AP_PASSWORD");
  
  dnsServer.start(
    DNS_PORT,
    "*",
    wifi.softAPIP()
  );

  server.on("/", HTTP_GET, handleRoot);

  server.on("/button", HTTP_GET, handleButton);

  server.onNotFound(handleNotFound);

  server.begin();

  Serial.println("Web server started");
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
}