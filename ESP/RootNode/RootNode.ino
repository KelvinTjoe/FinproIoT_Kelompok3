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

painlessMesh mesh;

//Root node punya satu buah array yang menyimpan data suhu dan kelembapan dari semua leaf 


// Callback ketika Root menerima pesan dari Leaf
void receivedCallback(uint32_t from, String &msg) {
  Serial.printf("[DEBUG] Pesan diterima dari node %u: %s\n", from, msg.c_str());
}

void dhtReadTask(void* pv){
  while(true){
    float h = dht.readHumidity();
    float t = dht.readTemperature();


  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  // Inisialisasi Mesh
  mesh.setDebugMsgTypes(ERROR | STARTUP | CONNECTION);
  mesh.init(MESH_PREFIX, MESH_PASSWORD, MESH_PORT);

  // Set sebagai ROOT
  mesh.setRoot(true);
  mesh.setContainsRoot(true);
  mesh.onReceive(&receivedCallback);

  dht.begin();



}

void loop() {
  // put your main code here, to run repeatedly:
  mesh.update();
}
