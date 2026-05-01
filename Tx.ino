//------- Nama Program : Koneksi Nirkabel -------
//------- Author : Keandra Indraputra -----
//               : Azriel Al Khafidz
//------- Versi : 10  ------
//------- Ownership : Pribadi------ 
//------- Deskripsi : Belajar Mengenai TX, RX, Cloud, dan MQTT ------
//------- Mikro: Heltec Wifi LoRa 32(V3) ------------
//------- Pekan Ke 6 --------------

//============================================================
// Heltec WiFi LoRa 32 V3 - LoRa TX 
//============================================================

#include <WiFi.h>
#include <PubSubClient.h>

// WIFI
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "unikom/iot/p6/12345678/data";

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("TX_12345678")) {
      Serial.println("TX Connected MQTT");
    } else {
      delay(500);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  // SIMULASI SENSOR
  float suhu = random(250, 350) / 10.0;
  float hum  = random(600, 900) / 10.0;

  String payload = "SUHU=" + String(suhu,1) + ";HUM=" + String(hum,1);

  Serial.println("Kirim: " + payload);

  client.publish(topic, payload.c_str());

  delay(500);
}