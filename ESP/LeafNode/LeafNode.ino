#include "DHT.h"
#include <Arduino.h>
#include <painlessMesh.h>
#include <WiFi.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// --- KONFIGURASI PIN OUT ---
// PIN GPIO 4 => DHT11 
// ---------------------------
#define DHTPIN 4
#define DHTTYPE DHT11
#define LEDPIN 2

DHT dht(DHTPIN, DHTTYPE);

#define MESH_PREFIX     "FinproKel3IoT" 
#define MESH_PASSWORD   "Ambatucrahsout"      
#define MESH_PORT       5555

painlessMesh mesh;

String leafName = "LeafNode1";

TimerHandle_t HeartbeatTimer;

bool LEDState = false;

void HeartbeatCallback(TimerHandle_t xTimer){
  LEDState = !LEDState;
  digitalWrite(LEDPIN, LEDState);
}


void dhtReadTask(void* pv){
  while(true){
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if(!isnan(t) || !isnan(h)){
      Serial.print("[DEBUG] DHT read; Kelembapan: ");
      Serial.print(h);
      Serial.print(" % | Suhu: ");
      Serial.print(t);
      Serial.println(" °C");
      String msg = String(h) + String(" ") + String(t);
      mesh.sendBroadcast(msg);
      Serial.println("[DEBUG] Data sent to Root");
    }

    vTaskDelay(2500 / portTICK_PERIOD_MS);
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  pinMode(LEDPIN, OUTPUT);

  mesh.setDebugMsgTypes(ERROR | STARTUP | CONNECTION);
  mesh.init(MESH_PREFIX, MESH_PASSWORD, MESH_PORT);

  dht.begin();

  HeartbeatTimer = xTimerCreate(
                    "HeartbeatTimer",
                    1000 / portTICK_PERIOD_MS, 
                    pdTRUE, 
                    NULL, 
                    HeartbeatCallback
                  );

  xTimerStart(HeartbeatTimer, 0);

  xTaskCreate(dhtReadTask, "dhtReadTask",  2048, NULL, 1, NULL);
}

void loop() {
  // put your main code here, to run repeatedly:
  mesh.update();
}
