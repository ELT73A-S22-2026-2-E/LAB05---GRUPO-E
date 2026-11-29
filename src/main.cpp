#include <Arduino.h>
#include <Ticker.h>
#include <DHT.h>

#define DHT_PIN   15
#define DHT_TIPO  DHT22

DHT dht(DHT_PIN, DHT_TIPO);
Ticker temporizador;

volatile bool leituraPendente = false;  // setada pelo temporizador
const float INTERVALO_S = 5.0;           // DHT22: minimo 2 s entre leituras
uint32_t seq = 0;

// Roda no contexto do temporizador: NADA de Serial/DHT/MQTT aqui
void aoEstourarTemporizador() {
  leituraPendente = true;
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\r\n=== Lab 05 - T2: DHT22 + temporizador ===");
  dht.begin();
  temporizador.attach(INTERVALO_S, aoEstourarTemporizador);
}

void loop() {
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