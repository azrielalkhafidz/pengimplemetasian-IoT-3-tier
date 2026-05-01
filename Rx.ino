//------- Nama Program : Koneksi Nirkabel -------
//------- Author : Keandra Indraputra -----
//               : Azriel Al Khafidz
//------- Versi : 10  ------
//------- Ownership : Pribadi------ 
//------- Deskripsi : Belajar Mengenai TX, RX, Cloud, dan MQTT ------
//------- Mikro: Heltec Wifi LoRa 32(V3) ------------
//------- Pekan Ke 6 --------------

//============================================================
// Heltec WiFi LoRa 32 V3 - LoRa RX 
//============================================================

#include <WiFi.h>
#include <PubSubClient.h>
#include <HTTPClient.h>

// ================= WIFI =================
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ================= MQTT (HIVEMQ CLOUD) =================
const char* MQTT_BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC = "unikom/iot/p6/12345678/data";

// LOGIN MQTT
const char* MQTT_USER = "unikom_iot";
const char* MQTT_PASS = "Unikom_12345";

// ================= THINGSPEAK =================
String WRITE_API_KEY = "DCNYEWRKCA9IYYKM";
String READ_API_KEY  = "9PE1TGE00X3F21HI";
String CHANNEL_ID    = "3357718";

const char* SERVER = "http://api.thingspeak.com/update";

// ================= OBJECT =================
WiFiClient espClient;
PubSubClient client(espClient);

// ================= DATA =================
float suhu = 0;
float hum  = 0;
int statusLED = 0;

#define LED 2

// ================= PARSING =================
void parseData(String data) {
  int sIndex = data.indexOf("SUHU=");
  int hIndex = data.indexOf("HUM=");

  if (sIndex >= 0 && hIndex >= 0) {
    suhu = data.substring(sIndex + 5, data.indexOf(";")).toFloat();
    hum  = data.substring(hIndex + 4).toFloat();
  }
}

// ================= KIRIM THINGSPEAK =================
void kirimThingSpeak() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = SERVER;
    url += "?api_key=" + WRITE_API_KEY;
    url += "&field1=" + String(suhu);
    url += "&field2=" + String(hum);
    url += "&field3=" + String(statusLED);

    http.begin(url);
    int code = http.GET();
    http.end();

    Serial.println("Kirim TS: " + String(code));
  }
}

// ================= BACA BUTTON =================
void bacaCommand() {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;

  String url = "http://api.thingspeak.com/channels/";
  url += CHANNEL_ID;
  url += "/fields/3/last.txt?api_key=" + READ_API_KEY;

  http.begin(url);
  int code = http.GET();

  if (code == 200) {
    String response = http.getString();

    Serial.println("Command: " + response);

    if (response == "1") {
      digitalWrite(LED, HIGH);
      statusLED = 1;
      Serial.println("LED ON");
    } else if (response == "0") {
      digitalWrite(LED, LOW);
      statusLED = 0;
      Serial.println("LED OFF");
    }
  }

  http.end();
}

// ================= CALLBACK MQTT =================
void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";

  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  Serial.println("=====================");
  Serial.println("Diterima MQTT:");
  Serial.println(msg);

  parseData(msg);

  Serial.print("Suhu: ");
  Serial.println(suhu);
  Serial.print("Hum : ");
  Serial.println(hum);

  kirimThingSpeak();
}

// ================= WIFI =================
void setupWiFi() {
  Serial.print("Connecting WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

// ================= MQTT =================
void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting MQTT...");

    // 🔥 LOGIN MQTT CLOUD
    if (client.connect("RX_12345678")) {
      client.subscribe(MQTT_TOPIC);
      Serial.println("Subscribe ke topic: " + String(MQTT_TOPIC));
      Serial.println("Connected to MQTT!");
    } else {
      Serial.print("Failed, rc=");
      Serial.println(client.state());
      delay(500);
    }
  }
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(LED, OUTPUT);

  setupWiFi();

  client.setServer(MQTT_BROKER, MQTT_PORT);
  client.setCallback(callback);

  Serial.println("System Ready");
}

// ================= LOOP =================
void loop() {

  if (!client.connected()) reconnectMQTT();
  client.loop();

  bacaCommand();

  delay(500);
}