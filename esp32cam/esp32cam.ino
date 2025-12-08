#include <Arduino.h>
#include <ESP32QRCodeReader.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <HTTPClient.h>

#include <PubSubClient.h>

char* ssid = "asd";
char* password = "12345678";
const char* mqtt_server = "broker.hivemq.com";

//scan button = warehouse/scanner/startScan
// warehouse/scanner/QRData
// ngirim data temperatur ke node red =    warehouse/sensor/temperature
// ngirim data kelembaban ke node red =    warehouse/sensor/humidity
// 
//https://finpro-io-t-kelompok3.vercel.app/cart/addCart/
ESP32QRCodeReader reader(CAMERA_MODEL_AI_THINKER);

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

void callback(char* topic, byte* message, unsigned int length){
  Serial.print("[DEBUG] Message arrived on topic: ");
  Serial.print(topic);

  String messageTemp;
  for (int i = 0; i < length; i++) {
    messageTemp += (char)message[i];
  }
  Serial.println(messageTemp);

  if(String(topic) == "warehouse/scanner/startScan"){
    Serial.println("Dapet startScan");
    while(WiFi.status() != WL_CONNECTED){
      setup_wifi();
      Serial.println("[DEBUG] WIFI Reconnected");
    }
    HTTPClient http;
    struct QRCodeData qrCodeData;

    if (reader.receiveQrCode(&qrCodeData, 100)) {
      Serial.println("[DEBUG] QRCode Scanned");
      if (qrCodeData.valid) {
        Serial.print("[DEBUG] Valid payload: ");
        Serial.println((const char *)qrCodeData.payload);
        String payload = String((const char *)qrCodeData.payload);
        http.begin(payload);
        int httpCode = http.GET();
        if(httpCode > 0){
          Serial.println("[DEBUG] HTTP Response Code:");
          Serial.println(httpCode);
        } else {
          Serial.println("[DEBUG] Error on HTTP request");
        }
        String itemId = payload.substring(54);
        client.publish("warehouse/scanner/QRData", itemId.c_str()); 
      }
      else {
        Serial.print("[DEBUG] Invalid payload: ");
        Serial.println((const char *)qrCodeData.payload);
      }

    }

    
  }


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
      // Subscribe to control topic
      client.subscribe("warehouse/scanner/startScan");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

// void onQrCodeTask(void *pvParameters) {
//   struct QRCodeData qrCodeData;

//   while (true) {
//     if (reader.receiveQrCode(&qrCodeData, 100)) {
//       Serial.println("Scanned new QRCode");
//       if (qrCodeData.valid) {
//         Serial.print("Valid payload: ");
//         Serial.println((const char *)qrCodeData.payload);
//       }
//       else {
//         Serial.print("Invalid payload: ");
//         Serial.println((const char *)qrCodeData.payload);
//       }
//     }
//     vTaskDelay(100 / portTICK_PERIOD_MS);
//   }
// }

void setup() {
  Serial.begin(115200);
  Serial.println();
  setup_wifi();

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  reader.setup();
  Serial.println("Setup QRCode Reader");

  reader.beginOnCore(1);
  Serial.println("Begin on Core 1");

  // xTaskCreate(onQrCodeTask, "onQrCode", 4 * 1024, NULL, 4, NULL);
}

void loop() {
  if(!client.connected()){
    reconnect();
  }
  client.loop();
  delay(100);
}