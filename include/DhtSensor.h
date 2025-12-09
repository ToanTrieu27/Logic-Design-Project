#ifndef DHT_SENSOR_H
#define DHT_SENSOR_H

#include <Arduino.h>
#include <DHT.h>


#define DHT_PIN   4
#define DHT_TYPE  DHT11

extern DHT dht;

void dht_init();

bool dht_read(float *temperature, float *humidity);

#endif
