#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

// ==== WiFi & MQTT ====
const char* ssid       = "Wokwi-GUEST";
const char* password   = "";
const char* mqttServer = "broker.hivemq.com";
const char* mqttTopic  = "pid/telemetry";

WiFiClient   espClient;
PubSubClient mqttClient(espClient);

// ==== PID GAINS ====
float Kp = 5.0;
float Ki = 0.1;
float Kd = 1.5;

float setpoint = 40.0;

// ==== PID internal state ====
float integral  = 0.0;
float prevError = 0.0;

// ==== Simulated room ====
float currentTemp = 25.0;
float ambientTemp = 25.0;
float heaterGain  = 0.05;
float thermalLoss = 0.02;

// ==== Timing ====
const float   dt       = 0.1;
unsigned long lastLoop = 0;

const int HEATER_LED = 26;


float computePID(float measured) {
  float error = setpoint - measured;
  integral += error * dt;
  integral = constrain(integral, -100, 100);
  float derivative = (error - prevError) / dt;
  prevError = error;
  float output = (Kp * error) + (Ki * integral) + (Kd * derivative);
  return constrain(output, 0.0, 255.0);
}


void simulatePlant(float heaterOutput) {
  float heatAdded = heaterOutput * heaterGain;
  float heatLost  = thermalLoss * (currentTemp - ambientTemp);
  currentTemp    += (heatAdded - heatLost) * dt;
}


void connectWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Connected!");
}


void reconnectMQTT() {
  while (!mqttClient.connected()) {
    if (mqttClient.connect("ESP32-PID")) {
      Serial.println("MQTT Connected!");
    } else {
      delay(2000);
    }
  }
}


void setup() {
  Serial.begin(115200);
  Serial.println("STARTED");
  pinMode(HEATER_LED, OUTPUT);
  connectWiFi();
  mqttClient.setServer(mqttServer, 1883);
  reconnectMQTT();
}


void loop() {
  unsigned long now = millis();

  if (now - lastLoop >= (unsigned long)(dt * 1000)) {
    lastLoop = now;

    float pidOutput = computePID(currentTemp);
    simulatePlant(pidOutput);
    analogWrite(HEATER_LED, (int)pidOutput);

    Serial.print("Setpoint:");
    Serial.print(setpoint, 1);
    Serial.print(",Temp:");
    Serial.print(currentTemp, 2);
    Serial.print(",Output:");
    Serial.println(pidOutput / 6.375);

    if (!mqttClient.connected()) reconnectMQTT();
    mqttClient.loop();

    char payload[120];
    snprintf(payload, sizeof(payload),
      "{\"setpoint\":%.1f,\"temp\":%.2f,\"output\":%.1f,\"error\":%.2f}",
      setpoint, currentTemp, pidOutput, setpoint - currentTemp);
    mqttClient.publish(mqttTopic, payload);
  }
}