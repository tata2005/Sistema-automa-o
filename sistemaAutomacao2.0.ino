#include <ESP8266WiFi.h>

// Dados da rede Wi-Fi
const char* ssid = "ssid";
const char* password = "password";

// Pino do relé (GPIO0 ou GPIO2 no ESP-01)
const int relePin = 0;

WiFiServer server(80);

void setup() {
  pinMode(relePin, OUTPUT);
  digitalWrite(relePin, LOW); // Relé desligado inicialmente

  IPAddress ip(192, 168, 0, 9);
  IPAddress gateway(192, 168, 0, 1);
  IPAddress subnet(255, 255, 255, 0);
  IPAddress dns(8, 8, 8, 8);

  WiFi.config(ip, gateway, subnet, dns);

  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.print("Conectando ao Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
  delay(1000);
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  while (!client.available()) delay(1);
  String request = client.readStringUntil('\n');
  client.flush();

  // Comandos AJAX
  if (request.indexOf("/ligar") != -1) {
    digitalWrite(relePin, HIGH);
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/plain");
    client.println("");
    client.println("Ligado");
    return;
  }

  if (request.indexOf("/desligar") != -1) {
    digitalWrite(relePin, LOW);
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/plain");
    client.println("");
    client.println("Desligado");
    return;
  }

  // Página HTML com AJAX
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("");
  client.println("<!DOCTYPE html><html><head><meta charset='UTF-8'><title>Controle da Luz</title>");
  client.println("<style>");
  client.println("body { font-family: Arial; text-align: center; margin-top: 50px; }");
  client.println("button { font-size: 20px; padding: 10px 20px; margin: 10px; }");
  client.println("#status { font-size: 18px; margin-top: 20px; }");
  client.println("</style>");
  client.println("<script>");
  client.println("function enviar(comando) {");
  client.println("  var xhttp = new XMLHttpRequest();");
  client.println("  xhttp.onreadystatechange = function() {");
  client.println("    if (this.readyState == 4 && this.status == 200) {");
  client.println("      document.getElementById('status').innerHTML = 'Status: ' + this.responseText;");
  client.println("    }");
  client.println("  };");
  client.println("  xhttp.open('GET', '/' + comando, true);");
  client.println("  xhttp.send();");
  client.println("}");
  client.println("</script>");
  client.println("</head><body>");
  client.println("<h1>Controle da Luz</h1>");
  client.println("<button onclick=\"enviar('ligar')\">Ligar</button>");
  client.println("<button onclick=\"enviar('desligar')\">Desligar</button>");
  client.println("<div id='status'>Status: Desligado</div>");
  client.println("</body></html>");
}

