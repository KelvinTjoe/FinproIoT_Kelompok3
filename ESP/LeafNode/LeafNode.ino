#include "DHT.h"
#include <Arduino.h>
#include <painlessMesh.h>
#include <WiFi.h>

// --- KONFIGURASI PIN OUT ---
// PIN GPIO 4 => DHT11 
// ---------------------------
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

#define MESH_PREFIX     "FinproKel3IoT" 
#define MESH_PASSWORD   "Ambatucrahsout"      
#define MESH_PORT       5555

void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:

}
