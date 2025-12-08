#include "DHT.h"
#include <Arduino.h>
#include <painlessMesh.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiClient.h>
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

char* ssid = "LimaraKitchen";
char* password = "Tanti456";
const char* mqtt_server = "broker.hivemq.com";

const char* temperature_topic = "warehouse/sensor/temperature";
const char* humidity_topic = "warehouse/sensor/humidity";

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.println("[DEBUG] Connecting to WiFi...");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("[DEBUG] WiFi connected");
  Serial.println("[DEBUG] IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Create a random client ID
    String clientId = "ESP-CAM-";
    clientId += String(random(0xffff), HEX);
    
    // Attempt to connect
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

painlessMesh mesh;

TimerHandle_t MQTTSendTimer;
TimerHandle_t HeartbeatTimer;

//Root node punya satu buah array yang menyimpan data suhu dan kelembapan dari semua leaf 
float tempData[2];
float humData[2];

bool LEDState = false;

void MQTTSendCallback(TimerHandle_t xTimer){
  //kirim data ke mqtt broker
  float tempAvg = (tempData[0] + tempData[1]) / 2.0;
  float humAvg = (humData[0] + humData[1]) / 2.0;
  client.publish(temperature_topic, String(tempAvg).c_str());
  client.publish(humidity_topic, String(humAvg).c_str());
  Serial.print("[DEBUG] Data dikirim ke MQTT Broker; Suhu Rata-rata: ");
  Serial.print(tempAvg);
  Serial.print(" °C | Kelembapan Rata-rata: ");
  Serial.print(humAvg);
  Serial.println(" %");
}

void HeartbeatCallback(TimerHandle_t xTimer){
  LEDState = !LEDState;
  digitalWrite(LEDPIN, LEDState);
}

// Callback ketika Root menerima pesan dari Leaf
void receivedCallback(uint32_t from, String &msg) {
  Serial.printf("[DEBUG] Pesan diterima dari node %u: %s\n", from, msg.c_str());

  //parse data dari leaf
  char* token = strtok((char*) msg.c_str(), " ");
  if(token != NULL){
    humData[0] = atof(token);
    token = strtok(NULL, " ");
    if(token != NULL){
      tempData[0] = atof(token);
      Serial.print("[DEBUG] Data dari Leaf disimpan: Suhu = ");
      Serial.print(tempData[0]);
      Serial.print(" °C | Kelembapan = ");
      Serial.print(humData[0]);
      Serial.println(" %");
    }
  }
}

void dhtReadTask(void* pv){
  while(true){
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if(!isnan(t) || !isnan(h)){
      tempData[0] = t;
      humData[0] = h;

      Serial.print("[DEBUG] DHT read; Suhu: ");
      Serial.print(t);
      Serial.print(" °C | Kelembapan: ");
      Serial.print(h);
      Serial.println(" %");
    }
    vTaskDelay(2500 / portTICK_PERIOD_MS);
  }
}



void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  pinMode(LEDPIN, OUTPUT);

  // Inisialisasi Mesh
  mesh.setDebugMsgTypes(ERROR | STARTUP | CONNECTION);
  mesh.init(MESH_PREFIX, MESH_PASSWORD, MESH_PORT);

  // Set sebagai ROOT
  mesh.setRoot(true);
  mesh.setContainsRoot(true);
  mesh.onReceive(&receivedCallback);

  dht.begin();

  HeartbeatTimer = xTimerCreate(
                    "HeartbeatTimer",
                    1000 / portTICK_PERIOD_MS, 
                    pdTRUE, 
                    NULL, 
                    HeartbeatCallback
                  );

  xTimerStart(HeartbeatTimer, 0);

  MQTTSendTimer = xTimerCreate(
                    "MQTTSendTimer",
                    2500 / portTICK_PERIOD_MS, 
                    pdTRUE, 
                    NULL, 
                    MQTTSendCallback
                  );

  xTimerStart(MQTTSendTimer, 0);

  xTaskCreate(dhtReadTask, "dhtReadTask",  2048, NULL, 1, NULL);

}

void loop() {
  // put your main code here, to run repeatedly:
  mesh.update();
  if(!client.connected()){
    reconnect();
  }
  client.loop();
}