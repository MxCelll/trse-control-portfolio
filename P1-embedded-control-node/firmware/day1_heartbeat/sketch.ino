#include <WiFi.h>
#include <PubSubClient.h>
#include "DHTesp.h"

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

const char* topic_heartbeat = "trse/p1/device01/heartbeat";
const char* device_id = "wokwi-esp32-01";

const int DHT_PIN = 15;
DHTesp dht;

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastPublish = 0;
int sequence = 0;

void setup_wifi() {
  Serial.print("Connecting to WiFi");
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected. IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Client ID unik: gabungan MAC ESP32 + millis
    String clientId = "TRSE-P1-" + String((uint32_t)ESP.getEfuseMac(), HEX) + "-" + String(millis(), HEX);
    Serial.print(" (ClientId: ");
    Serial.print(clientId);
    Serial.print(") ");

    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" retry in 3s");
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setSocketTimeout(10); // timeout TCP 10 detik
  randomSeed(micros());
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  unsigned long now = millis();
  if (now - lastPublish >= 5000) {
    lastPublish = now;

    TempAndHumidity data = dht.getTempAndHumidity();
    if (isnan(data.temperature) || isnan(data.humidity)) {
      Serial.println("DHT read failed, skipping publish");
      return;
    }

    sequence++;
    String payload = String("{\"schema\":\"p1.heartbeat.v1\",")
                   + "\"device_id\":\"" + device_id + "\","
                   + "\"sequence\":" + String(sequence) + ","
                   + "\"uptime_ms\":" + String(now) + ","
                   + "\"temperature_c\":" + String(data.temperature, 1) + ","
                   + "\"humidity_pct\":" + String(data.humidity, 1) + ","
                   + "\"status\":\"ok\"}";

    bool ok = client.publish(topic_heartbeat, payload.c_str());
    Serial.print("Published heartbeat (ok=");
    Serial.print(ok ? "1" : "0");
    Serial.print("): ");
    Serial.println(payload);
  }
}