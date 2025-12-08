#include "DHT.h"

// --- KONFIGURASI HARDWARE ---
// Gunakan Pin D4 (GPIO 4) untuk Data DHT11 pada ESP32 Dev Module
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  Serial.println("--- Node Sensor Gudang Started ---");
  dht.begin();
}

void loop() {
  delay(2000); // Tunggu 2 detik

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal baca sensor! Cek kabel.");
    return;
  }

  Serial.print("Kelembapan: ");
  Serial.print(h);
  Serial.print("%  |  Suhu: ");
  Serial.print(t);
  Serial.println("°C");
}