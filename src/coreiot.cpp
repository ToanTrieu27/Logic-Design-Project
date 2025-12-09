#include "coreiot.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <freertos/semphr.h>

// --- USER CONFIGURATION ---
const char* WIFI_SSID     = "Tan Tien 70";      // <--- CHANGE THIS
const char* WIFI_PASSWORD = "namphuong";  // <--- CHANGE THIS

const char* MQTT_SERVER   = "app.coreiot.io"; 
const int   MQTT_PORT     = 1883;
const char* DEVICE_TOKEN  = "6mBKcJ32D9kzXZ1aMWFU"; // Your Device Token

// --- GLOBAL OBJECTS ---
WiFiClient espClient;
PubSubClient client(espClient);
SemaphoreHandle_t mqttMutex; // Lock to prevent tasks from crashing each other

void setup_wifi() {
    delay(10);
    Serial.println();
    Serial.print("Connecting to WiFi: ");
    Serial.println(WIFI_SSID);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
}

void reconnect() {
    // Loop until we're reconnected
    while (!client.connected()) {
        Serial.print("Attempting MQTT connection...");
        // Attempt to connect using the Token as the Client ID (or User Name)
        // For ThingsBoard/CoreIOT: connect(ClientID, UserName, Password)
        // UserName is the Token. Password is NULL.
        if (client.connect("ESP32_Device", DEVICE_TOKEN, NULL)) {
            Serial.println("connected");
        } else {
            Serial.print("failed, rc=");
            Serial.print(client.state());
            Serial.println(" try again in 5 seconds");
            delay(5000);
        }
    }
}

void coreiot_init() {
    mqttMutex = xSemaphoreCreateMutex(); // Create the lock
    setup_wifi();
    client.setServer(MQTT_SERVER, MQTT_PORT);
}

void coreiot_loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();
}

// Helper to actually send the data safely
void send_telemetry(String payload) {
    if(mqttMutex != NULL) {
        // Wait for the lock (wait max 1 second)
        if(xSemaphoreTake(mqttMutex, (TickType_t) 1000) == pdTRUE) {
            
            if (client.connected()) {
                // Core IoT (ThingsBoard) standard topic
                client.publish("v1/devices/me/telemetry", payload.c_str());
                Serial.print("[CoreIoT] Sent: ");
                Serial.println(payload);
            }
            
            // Give back the lock
            xSemaphoreGive(mqttMutex);
        } else {
            Serial.println("[CoreIoT] Error: MQTT Busy, packet dropped.");
        }
    }
}

void coreiot_publish(const char* attribute, float value) {
    // Format: {"attribute": value}
    String payload = "{\"" + String(attribute) + "\":" + String(value) + "}";
    send_telemetry(payload);
}

void coreiot_publish(const char* attribute, const String& value) {
    // Format: {"attribute": "value"}
    String payload = "{\"" + String(attribute) + "\":\"" + value + "\"}";
    send_telemetry(payload);
}