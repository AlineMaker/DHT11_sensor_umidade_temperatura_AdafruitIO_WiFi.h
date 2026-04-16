#include "AdafruitIO_WiFi.h"
#include <DHT.h>

#define IO_USERNAME "aline2026"
#define IO_KEY "aio_fbqP06U6WWy6hCeIz4RQxQ3Kv9Ha"

#define WIFI_SSID "Aline"
#define WIFI_PASS "aaaa1234"

#define DHTPIN 14
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

AdafruitIO_WiFi io(IO_USERNAME,IO_KEY,WIFI_SSID,WIFI_PASS);

AdafruitIO_Feed *temperatura = io.feed("temperatura");
AdafruitIO_Feed *umidade = io.feed("umidade");

float ultimaTemp = -1000;
float ultimaUmidade = -1000;

void setup() {
  Serial.begin(115200);
  delay(10000);
  dht.begin();

  Serial.print("Iniciando conexão com Adafruit IO...");
  io.connect();

  while(io.status() < AIO_CONNECTED){
    Serial.print("status:");
    Serial.println(io.statusText());
    delay(1000);
  }
    Serial.print("Connecting to Adafruti IO");

}

void loop() {
  io.run();

  if(io.status() != AIO_CONNECTED) {
    Serial.print("Desconectado: ");
    Serial.println(io.statusText());
    return;
  }

  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("Erro ao ler o DHT11");
    delay(2000);
    return;
  }

  if (abs(temp - ultimaTemp) >= 0.2) {
    Serial.print("Temperatura: ");
    Serial.print(temp);
    Serial.println(" °C");

    temperatura->save(temp);
    ultimaTemp = temp;
  }

    if (abs(hum - ultimaUmidade) >= 1.0) {
    Serial.print("Umidade: ");
    Serial.print(hum);
    Serial.println(" %");

    umidade->save(hum);
    ultimaUmidade = hum;
  }

  delay(3000);

}
