#ifndef COREIOT_H
#define COREIOT_H

#include <Arduino.h>

// Initialize WiFi and MQTT (Call this in setup)
void coreiot_init();

// Call this in the main loop to keep the connection alive
void coreiot_loop();

// Publish a number (e.g., Temperature, Humidity, Gas PPM)
// Example: coreiot_publish("temperature", 30.5);
void coreiot_publish(const char* attribute, float value);

// Publish a string (e.g., RFID UID, Status messages)
// Example: coreiot_publish("rfid_uid", "A1:B2:C3:D4");
void coreiot_publish(const char* attribute, const String& value);

#endif