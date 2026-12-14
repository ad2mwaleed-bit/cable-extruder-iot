#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const char* topic = "factory/extruder/line1";

const int PIN_TEMP = 34;
const int PIN_SPEED = 35;
const int PIN_THICK = 32;
const int PIN_ALARM = 26;

WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);
  pinMode(PIN_ALARM, OUTPUT);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  client.setServer(mqtt_server, 1883);
}

void reconnect() {
  while (!client.connected()) {
    String clientId = "ESP32-Extruder-" + String(random(0xffff), HEX);
    if (!client.connect(clientId.c_str())) delay(1000);
  }
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  float temp = map(analogRead(PIN_TEMP), 0, 4095, 1600, 2400) / 10.0;     // 160.0 to 240.0 deg C
  float speed = map(analogRead(PIN_SPEED), 0, 4095, 200, 1200) / 10.0;   // 20.0 to 120.0 m/min
  float thick = map(analogRead(PIN_THICK), 0, 4095, 80, 250) / 100.0;    // 0.80 to 2.50 mm

  String status = "NORMAL";
  if (temp > 215.0 || thick < 1.10 || thick > 2.10) {
    status = "ALERT";
    digitalWrite(PIN_ALARM, HIGH);
  } else {
    digitalWrite(PIN_ALARM, LOW);
  }

  String payload = "{\"temp\":" + String(temp, 1) +
                   ",\"speed\":" + String(speed, 1) +
                   ",\"thick\":" + String(thick, 2) +
                   ",\"status\":\"" + status + "\"}";

  client.publish(topic, payload.c_str());
  Serial.println(payload);
  delay(1500);
}
