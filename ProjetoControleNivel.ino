#include <WiFi.h>
#include <WebServer.h>

#include "config.h"
#include "web_page.h"

WebServer server(80);

int nivelPercentual = 0;
int leituraSensor = 0;

bool bombaLigada = false;

String statusNivel = "NIVEL BAIXO";
String corStatus = "#ef4444";

void atualizarNivel() {

  leituraSensor = analogRead(PIN_SENSOR);

  nivelPercentual = map(
      leituraSensor,
      SENSOR_SECO,
      SENSOR_CHEIO,
      0,
      100);

  nivelPercentual = constrain(nivelPercentual, 0, 100);

  // =====================================
  // Controle ON/OFF com histerese
  // =====================================

  if (nivelPercentual < NIVEL_MINIMO) {
    bombaLigada = true;
  }

  if (nivelPercentual >= NIVEL_MAXIMO) {
    bombaLigada = false;
  }

  // =====================================
  // Semáforo
  // =====================================

  // Verde sempre acima de 40%
  digitalWrite(
      LED_VERDE,
      nivelPercentual >= NIVEL_MINIMO);

  // Vermelho apenas abaixo de 40%
  digitalWrite(
      LED_VERMELHO,
      nivelPercentual < NIVEL_MINIMO);

  // =====================================
  // Status exibido na interface
  // =====================================

  if (bombaLigada) {

    if (nivelPercentual < NIVEL_MINIMO) {

      statusNivel = "NIVEL BAIXO";
      corStatus = "#ef4444";

    } else {

      statusNivel = "ENCHENDO";
      corStatus = "#facc15";

    }

  }
  else {

    statusNivel = "RESERVATORIO CHEIO";
    corStatus = "#22c55e";

  }

  // =====================================
  // LED amarelo = bomba
  // =====================================

  digitalWrite(
      LED_BOMBA,
      bombaLigada ? HIGH : LOW);
}

void handleRoot() {
  server.send_P(200, "text/html", MAIN_page);
}

void handleDados() {

  atualizarNivel();

  String json = "{";

  json += "\"nivel\":" + String(nivelPercentual) + ",";
  json += "\"leitura\":" + String(leituraSensor) + ",";

  json += "\"nivelMinimo\":" + String(NIVEL_MINIMO) + ",";
  json += "\"nivelMaximo\":" + String(NIVEL_MAXIMO) + ",";

  json += "\"status\":\"" + statusNivel + "\",";
  json += "\"cor\":\"" + corStatus + "\",";

  json += "\"bomba\":";
  json += (bombaLigada ? "true" : "false");
  json += ",";

  json += "\"wifi\":";
  json += (WiFi.status() == WL_CONNECTED ? "true" : "false");

  json += "}";

  server.send(200, "application/json", json);
}

void setup() {

  Serial.begin(115200);

  pinMode(PIN_SENSOR, INPUT);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_BOMBA, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_BOMBA, LOW);
  digitalWrite(LED_VERMELHO, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Conectando ao Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/dados", handleDados);

  server.begin();

  Serial.println("Servidor iniciado");
}

void loop() {
  server.handleClient();
}