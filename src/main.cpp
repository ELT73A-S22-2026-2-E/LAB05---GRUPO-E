#include <Arduino.h>
#include <WiFi.h>
#include <Ticker.h>
#include <DHT.h>

#define DHT_PIN   15
#define DHT_TIPO  DHT22

const char *WIFI_SSID  = "Wokwi-GUEST";
const char *WIFI_SENHA = "";

DHT dht(DHT_PIN, DHT_TIPO);
Ticker temporizador;

volatile bool leituraPendente = false;
const float INTERVALO_S = 5.0;
uint32_t seq = 0;

void aoEstourarTemporizador() {
  leituraPendente = true;
}

void conectarWiFi() {
  Serial.printf("[WiFi] conectando a %s", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_SENHA, 6);  // canal 6 acelera no Wokwi
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print('.');
  }
  Serial.printf("\r\n[WiFi] conectado, IP %s\r\n", WiFi.localIP().toString().c_str());
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\r\n=== Lab 05 ===");
  dht.begin();
  conectarWiFi();
  temporizador.attach(INTERVALO_S, aoEstourarTemporizador);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) conectarWiFi();

  if (leituraPendente) {
    leituraPendente = false;
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (isnan(t) || isnan(h)) {
        Serial.println("[DHT] falha na leitura (NaN) - descartada");
      return;
    }
    seq++;
    Serial.printf("[DHT] seq=%lu t=%.1f C h=%.1f %% (%lu ms)\r\n",
                  (unsigned long)seq, t, h, (unsigned long)millis());
  }
}